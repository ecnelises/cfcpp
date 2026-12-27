#include "backend/backend.hpp"
#include <algorithm>
#include <bit>

namespace cf::backend {
using namespace ir;

namespace {
uint32_t flags(Reloc r) {
  // External relocation: symbol index in the low 24 bits, followed by
  // r_pcrel, r_length, r_extern and r_type.
  switch (r) {
  case Absolute:
    return 0x0e000000;
  case CallTarget:
    return 0x2d000000;
  case Page:
    return 0x3d000000;
  case PageOff:
    return 0x4c000000;
  case GotPage:
    return 0x5d000000;
  case GotPageOff:
    return 0x6c000000;
  case TlvPage:
    return 0x8d000000;
  case TlvPageOff:
    return 0x9c000000;
  default:
    fail("unsupported arm64 Mach-O relocation");
  }
}
} // namespace
string macho(const Image &im) {
  // Relocations reserve the top byte for the type and flags.
  if (im.symbols.size() > (1u << 24))
    fail("Mach-O symbol index exceeds 24 bits");
  Bytes out, symbols, strings;
  int count = im.section_count();
  uint32_t segment = 72 + count * 80, commands = segment + 24 + 24 + 80;
  uint32_t max_sec_align = 16;
  for (int i = 0; i < count; ++i)
    max_sec_align = std::max(max_sec_align, im.seg[i].max_align);
  auto fileoff = uint32_t(align_up(32 + commands, max_sec_align));
  out.u32(0xfeedfacf);
  out.u32(0x0100000c);
  out.u32(0);
  out.u32(1);
  out.u32(4);
  out.u32(commands);
  out.u32(0x2000);
  out.u32(0);
  out.pad(fileoff - 32);
  uint32_t start[Undefined], reloc[Undefined] = {};
  for (int i = 0; i < count; ++i) {
    out.align(std::max<uint32_t>(16, im.seg[i].max_align));
    start[i] = out.pos();
    out.data += im.seg[i].data;
  }
  uint32_t length = out.pos() - fileoff;
  out.align(8);
  strings.u8(0);
  std::unordered_map<string, uint32_t> index;
  uint32_t local = 0, defined = 0, undefined = 0;
  for (auto &s : im.symbols) {
    index[s.name] = symbols.pos() / 16;
    symbols.u32(strings.cstr(im.target.symbol(s.name)));
    bool external = s.section == Undefined;
    symbols.u8(external ? 1 : s.local ? 0xe : 0xf);
    symbols.u8(external ? 0 : int(s.section) + 1);
    symbols.u16(s.weak ? 0x80 : 0);
    symbols.u64(external ? 0 : start[s.section] - fileoff + s.offset);
    ++(s.local ? local : external ? undefined : defined);
  }
  for (int i = 0; i < count; ++i) {
    auto refs = im.seg[i].refs;
    if (!refs.empty())
      reloc[i] = out.pos();
    std::ranges::sort(refs,
                      [](auto &a, auto &b) { return a.offset > b.offset; });
    for (auto &r : refs) {
      out.u32(r.offset);
      out.u32(flags(r.kind) | index.at(r.symbol));
      if (r.addend) {
        if (r.kind != Absolute)
          fail("nonzero Mach-O instruction addend");
        out.patch(start[i] + r.offset, r.addend, 8);
      }
    }
  }
  Bytes c;
  c.u32(0x19);
  c.u32(segment);
  c.pad(16);
  c.u64(0);
  c.u64(length);
  c.u64(fileoff);
  c.u64(length);
  c.u32(7);
  c.u32(7);
  c.u32(count);
  c.u32(0);
  for (int i = 0; i < count; ++i) {
    constexpr string_view sections[] = {
        "__text",          "__const",       "__data",       "__mod_init_func",
        "__mod_term_func", "__thread_data", "__thread_vars"};
    c.fixed(sections[i], 16);
    // dyld cannot rebase pointers in executable pages. The linker moves
    // __DATA,__const into its read-only segment after applying fixups.
    bool data = i >= Writable || (i == RoData && !im.seg[i].refs.empty());
    c.fixed(data ? "__DATA" : "__TEXT", 16);
    c.u64(start[i] - fileoff);
    c.u64(im.seg[i].pos());
    c.u32(start[i]);
    uint32_t p2 = std::countr_zero(std::max<uint32_t>(16, im.seg[i].max_align));
    c.u32(i == InitArray || i == FiniArray || i == ThreadVars ? 3 : p2);
    c.u32(reloc[i]);
    c.u32(uint32_t(im.seg[i].refs.size()));
    c.u32(i == Text         ? 0x80000400
          : i == InitArray  ? 9
          : i == FiniArray  ? 10
          : i == ThreadData ? 0x11
          : i == ThreadVars ? 0x13
                            : 0);
    c.pad(12);
  }
  c.u32(0x32);
  c.u32(24);
  c.u32(1);
  c.u32(macos_major << 16);
  c.u32(macos_major << 16);
  c.u32(0);
  c.u32(2);
  c.u32(24);
  c.u32(out.pos());
  c.u32(uint32_t(im.symbols.size()));
  out.data += symbols.data;
  strings.align(8);
  c.u32(out.pos());
  c.u32(strings.pos());
  out.data += strings.data;
  c.u32(0xb);
  c.u32(80);
  c.u32(0);
  c.u32(local);
  c.u32(local);
  c.u32(defined);
  c.u32(local + defined);
  c.u32(undefined);
  c.pad(48);
  if (c.pos() != commands)
    fail("internal Mach-O command size mismatch");
  out.data.replace(32, commands, c.data);
  return std::move(out.data);
}
} // namespace cf::backend
