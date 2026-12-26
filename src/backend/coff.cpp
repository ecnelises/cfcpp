#include "backend/backend.hpp"
#include <algorithm>
#include <bit>

namespace cf::backend {
using namespace ir;

namespace {
uint16_t kind(Target t, Reloc r) {
  if (t.arch == Target::X64) {
    if (r == Absolute)
      return 1; // IMAGE_REL_AMD64_ADDR64
    if (r == SectionOff32)
      return 11; // IMAGE_REL_AMD64_SECREL
    if (r == CallTarget || r == Pc32)
      return 4;
  } else {
    if (r == Absolute)
      return 14; // IMAGE_REL_ARM64_ADDR64
    if (r == CallTarget)
      return 3;
    if (r == Page)
      return 4;
    if (r == PageOff)
      return 6;
    if (r == SectionHi)
      return 10; // IMAGE_REL_ARM64_SECREL_HIGH12A
    if (r == SectionLo)
      return 9; // IMAGE_REL_ARM64_SECREL_LOW12A
  }
  fail("unsupported COFF relocation");
}
constexpr string_view names[] = {
    ".text", ".rdata",   ".data",    ".CRT$XCU", ".CRT$XPU", ".tls$CF", "",
    ".tls",  ".tls$ZZZ", ".CRT$XCA", ".CRT$XCZ", ".CRT$XPA", ".CRT$XPZ"};
static_assert(std::size(names) == Undefined);
struct Part {
  Section section;
  Segment segment;
  bool comdat = false;
  uint32_t align = 16;
};
struct Location {
  int section = 0;
  uint32_t offset = 0;
};
// IMAGE_COMDAT_SELECT_ANY applies to an entire section. Give each weak
// definition its own contribution and rebase both the symbols and fixups.
// Keep all the startup hooks, including those without named definitions.
struct Layout {
  vector<Part> parts;
  std::unordered_map<string, Location> locations;
  explicit Layout(const Image &im) {
    for (int k = 0; k < im.section_count(); ++k) {
      auto section = Section(k);
      auto &source = im.seg[section];
      if (k >= InitArray && source.data.empty())
        continue;
      uint32_t sec_align = std::max<uint32_t>(16, source.max_align);
      int primary = int(parts.size());
      parts.push_back({section, {}, false, sec_align});
      vector<const Symbol *> items;
      for (auto &sym : im.symbols)
        if (sym.section == section)
          items.push_back(&sym);
      if (std::ranges::none_of(items, [](auto s) { return s->weak; })) {
        parts.back().segment = source;
        for (auto s : items)
          locations[s->name] = {primary + 1, s->offset};
        continue;
      }
      std::ranges::sort(items, {}, &Symbol::offset);
      auto refs = source.refs;
      std::ranges::sort(refs, {}, &Reference::offset);
      auto it = refs.begin();
      for (auto sym : items) {
        int index = primary;
        if (sym->weak) {
          index = int(parts.size());
          parts.push_back({section, {}, true, sec_align});
        }
        auto &dst = parts[index].segment;
        dst.align(parts[index].align);
        auto at = dst.pos();
        locations[sym->name] = {index + 1, at};
        dst.data.append(source.data, sym->offset, sym->size);
        while (it != refs.end() && it->offset < sym->offset + sym->size) {
          if (it->offset < sym->offset)
            fail("COFF relocation outside symbol");
          auto ref = *it++;
          ref.offset = ref.offset - sym->offset + at;
          dst.refs.push_back(std::move(ref));
        }
      }
      if (it != refs.end())
        fail("COFF relocation outside symbol");
    }
    if (parts.size() > 32767)
      fail("COFF section count exceeds small object format");
  }
};
} // namespace
string coff(const Image &im) {
  Layout layout(im);
  Bytes out, strings, symbols;
  out.u16(im.target.arch == Target::X64 ? 0x8664 : 0xaa64);
  int count = int(layout.parts.size());
  out.u16(count);
  out.u32(0);
  out.u32(0);
  out.u32(0);
  out.u16(0);
  out.u16(0);
  out.pad(count * 40);
  strings.u32(0);
  std::unordered_map<string, uint32_t> index;
  for (int i = 0; i < count; ++i) {
    auto &part = layout.parts[i];
    if (!part.comdat)
      continue;
    auto &s = part.segment;
    symbols.fixed(names[part.section], 8);
    symbols.u32(0);
    symbols.u16(i + 1);
    symbols.u16(0);
    symbols.u8(3); // IMAGE_SYM_CLASS_STATIC
    symbols.u8(1);
    symbols.u32(s.pos());
    symbols.u16(std::min<size_t>(s.refs.size(), 65535));
    symbols.u16(0);
    symbols.u32(0);
    symbols.u16(i + 1);
    symbols.u8(2); // IMAGE_COMDAT_SELECT_ANY
    symbols.pad(3);
  }
  auto name = [&](const string &n) {
    if (n.size() <= 8)
      symbols.fixed(n, 8);
    else {
      symbols.u32(0);
      symbols.u32(strings.cstr(n));
    }
  };
  for (auto &s : im.symbols) {
    index[s.name] = symbols.pos() / 18;
    name(s.name);
    // A COMDAT coalesces matching inline definitions. A strong definition
    // in another unit must also take precedence over a weak fallback, such
    // as the empty hook for an external thread variable.
    if (s.weak && s.section == Text) {
      symbols.pad(8);
      symbols.u8(105); // IMAGE_SYM_CLASS_WEAK_EXTERNAL
      symbols.u8(1);
      symbols.u32(index[s.name] + 2);
      symbols.u32(3); // IMAGE_WEAK_EXTERN_SEARCH_ALIAS
      symbols.pad(10);
      name(".weak." + s.name);
    }
    auto loc =
        s.section == Undefined ? Location{} : layout.locations.at(s.name);
    symbols.u32(loc.offset);
    symbols.u16(loc.section);
    symbols.u16(s.section == Text ? 0x20 : 0);
    symbols.u8(s.local ? 3 : 2);
    symbols.u8(0);
  }
  for (int i = 0; i < count; ++i) {
    auto &part = layout.parts[i];
    auto &s = part.segment;
    out.align(part.align);
    uint32_t start = out.pos();
    out.data += s.data;
    uint32_t reloc = out.pos();
    bool overflow = s.refs.size() >= 0xffff;
    if (overflow) {
      out.u32(s.refs.size() + 1);
      out.pad(6);
    }
    for (auto &r : s.refs) {
      out.u32(r.offset);
      out.u32(index.at(r.symbol));
      out.u16(kind(im.target, r.kind));
      if (r.addend) {
        if (r.kind != Absolute)
          fail("nonzero COFF instruction addend");
        out.patch(start + r.offset, r.addend, 8);
      }
    }
    Bytes hdr;
    hdr.fixed(names[part.section], 8);
    hdr.pad(8);
    hdr.u32(s.pos());
    hdr.u32(s.pos() ? start : 0);
    hdr.u32(s.refs.empty() ? 0 : reloc);
    hdr.u32(0);
    hdr.u16(overflow ? 0xffff : s.refs.size());
    hdr.u16(0);
    uint32_t align_bits = (std::countr_zero(part.align) + 1u) << 20;
    uint32_t flags = part.section == Text     ? (0x60000020 | align_bits)
                     : part.section == RoData ? (0x40000040 | align_bits)
                                              : (0xc0000040 | align_bits);
    if (part.section == InitArray || part.section == FiniArray ||
        (part.section >= InitStart && part.section <= FiniEnd))
      flags = 0x40400040;
    if (part.comdat)
      flags |= 0x00001000;
    hdr.u32(flags | (overflow ? 0x01000000 : 0));
    out.data.replace(20 + 40 * i, 40, hdr.data);
  }
  out.patch(8, out.pos());
  out.patch(12, symbols.pos() / 18);
  strings.patch(0, strings.pos());
  out.data += symbols.data;
  out.data += strings.data;
  return std::move(out.data);
}
} // namespace cf::backend
