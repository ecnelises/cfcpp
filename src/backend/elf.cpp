#include "backend/backend.hpp"
#include <algorithm>
#include <unordered_set>

namespace cf::backend {
using namespace ir;

namespace {
// ELF64 relocation numbers from the System V processor supplements.
uint32_t kind(Target t, Reloc r) {
  if (t.arch == Target::X64) {
    if (r == Absolute)
      return 1; // R_X86_64_64
    if (r == ThreadOff32)
      return 23; // R_X86_64_TPOFF32
    if (r == Pc32)
      return 2;
    if (r == CallTarget)
      return 4; // R_X86_64_PLT32
  } else if (t.arch == Target::ARM64) {
    if (r == Absolute)
      return 257; // R_AARCH64_ABS64
    if (r == ThreadHi)
      return 549; // R_AARCH64_TLSLE_ADD_TPREL_HI12
    if (r == ThreadLo)
      return 551; // R_AARCH64_TLSLE_ADD_TPREL_LO12_NC
    if (r == Page)
      return 275;
    if (r == PageOff)
      return 277;
    if (r == CallTarget)
      return 283;
  } else {
    if (r == Absolute)
      return 2; // R_RISCV_64
    if (r == CallTarget)
      return 19;
    if (r == ThreadHi)
      return 29; // R_RISCV_TPREL_HI20
    if (r == ThreadLo)
      return 30; // R_RISCV_TPREL_LO12_I
    if (r == ThreadAdd)
      return 32; // R_RISCV_TPREL_ADD
    if (r == Hi20)
      return 23;
    if (r == Lo12)
      return 24;
  }
  fail("unsupported ELF relocation");
}
struct Part {
  string name;
  uint32_t type;
  uint64_t flags, align;
  uint32_t link = 0, info = 0, entry = 0;
  Bytes content;
};
} // namespace
string elf(const Image &im) {
  // Avoid empty startup tables. Their presence changes the behavior of
  // some loaders and triggers diagnostics from ld.bfd.
  vector<Part> parts{{"", 0, 0, 0},
                     {".text", 1, 6, 16},
                     {".rodata", 1, 2, 16},
                     {".data", 1, 3, 16}};
  int index_of[Undefined] = {1, 2, 3};
  for (int i = InitArray; i < Undefined; ++i)
    if (!im.seg[i].data.empty()) {
      index_of[i] = int(parts.size());
      if (i == ThreadData) {
        parts.push_back(
            {".tdata", 1, 0x403, 16}); // SHF_TLS | SHF_ALLOC | SHF_WRITE
        continue;
      }
      parts.push_back({i == InitArray ? ".init_array" : ".fini_array",
                       i == InitArray ? 14u : 15u, 3, 8, 0, 0, 8});
    }
  uint32_t count = uint32_t(parts.size() - 1), symbols = count * 2 + 1,
           strings = symbols + 1, sections = symbols + 2;
  for (uint32_t n = 1; n <= count; ++n)
    parts.push_back({".rela" + parts[n].name, 4, 0x40, 8, symbols, n, 24});
  parts.push_back({".symtab", 2, 0, 8, strings, 1, 24});
  parts.push_back({".strtab", 3, 0, 1});
  parts.push_back({".shstrtab", 3, 0, 1});
  parts.push_back({".note.GNU-stack", 1, 0, 1});
  auto &sym = parts[symbols].content;
  auto &names = parts[strings].content;
  auto &sh = parts[sections].content;
  sym.pad(24);
  names.u8(0);
  std::unordered_map<string, uint64_t> index;
  std::unordered_set<string> external_tls;
  for (auto &ref : im.seg[Text].refs)
    if (ref.kind == ThreadOff32 || ref.kind == ThreadHi)
      external_tls.insert(ref.symbol);
  for (auto &s : im.symbols) {
    index[s.name] = sym.pos() / 24;
    sym.u32(names.cstr(s.name));
    int type = s.section == ThreadData || external_tls.contains(s.name) ? 6
               : s.section == Text                                      ? 2
               : s.section == Undefined || !s.size                      ? 0
                                                                        : 1;
    sym.u8((s.local ? 0 : s.weak ? 32 : 16) | type);
    sym.u8(0);
    sym.u16(s.section == Undefined ? 0 : index_of[s.section]);
    sym.u64(s.offset);
    sym.u64(s.size);
    if (s.local)
      ++parts[symbols].info;
  }
  for (int i = 0; i < Undefined; ++i) {
    if (!index_of[i])
      continue;
    if (i == RoData || i == Writable || i == ThreadData)
      parts[index_of[i]].align = std::max<uint64_t>(16, im.seg[i].max_align);
    parts[index_of[i]].content.data = im.seg[i].data;
    auto &rela = parts[index_of[i] + count].content;
    for (auto &r : im.seg[i].refs) {
      rela.u64(r.offset);
      rela.u64((index.at(r.symbol) << 32) | kind(im.target, r.kind));
      int64_t adjust = im.target.arch == Target::X64 &&
                               (r.kind == Pc32 || r.kind == CallTarget)
                           ? -4
                           : 0;
      rela.u64(uint64_t(r.addend) + adjust);
    }
  }
  vector<uint32_t> offsets;
  for (auto &p : parts)
    offsets.push_back(sh.cstr(p.name));
  Bytes out;
  out.fixed("\177ELF\2\1\1", 16);
  out.u16(1);
  out.u16(im.target.arch == Target::X64     ? 62
          : im.target.arch == Target::ARM64 ? 183
                                            : 243);
  out.u32(1);
  out.u64(0);
  out.u64(0);
  out.u64(0);
  out.u32(im.target.arch == Target::RV64 ? 4 : 0); // RV64 LP64D
  out.u16(64);
  out.u16(0);
  out.u16(0);
  out.u16(64);
  out.u16(uint16_t(parts.size()));
  out.u16(sections);
  Bytes table;
  table.pad(64);
  for (size_t i = 1; i < std::size(parts); ++i) {
    auto &p = parts[i];
    out.align(p.align);
    table.u32(offsets[i]);
    table.u32(p.type);
    table.u64(p.flags);
    table.u64(0);
    table.u64(out.pos());
    table.u64(p.content.pos());
    table.u32(p.link);
    table.u32(p.info);
    table.u64(p.align);
    table.u64(p.entry);
    out.data += p.content.data;
  }
  out.align(8);
  out.patch(40, out.pos(), 8);
  out.data += table.data;
  return std::move(out.data);
}
} // namespace cf::backend
