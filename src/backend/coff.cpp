#include "backend/backend.hpp"
#include <algorithm>
#include <bit>
#include <climits>

namespace cf::backend {
using namespace ir;

namespace {
uint16_t kind(Target t, Reloc r) {
  if (t.arch == Target::X64) {
    if (r == Absolute)
      return 1; // IMAGE_REL_AMD64_ADDR64
    if (r == ImageRelative32)
      return 3; // IMAGE_REL_AMD64_ADDR32NB
    if (r == SectionOff32)
      return 11; // IMAGE_REL_AMD64_SECREL
    if (r == CallTarget || r == Pc32)
      return 4;
  } else {
    if (r == Absolute)
      return 14; // IMAGE_REL_ARM64_ADDR64
    if (r == ImageRelative32)
      return 2; // IMAGE_REL_ARM64_ADDR32NB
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
constexpr string_view names[] = {".text",    ".rdata",   ".data",    ".CRT$XCU",
                                 ".CRT$XPU", ".tls$CF",  "",         ".tls",
                                 ".tls$ZZZ", ".CRT$XCA", ".CRT$XCZ", ".CRT$XPA",
                                 ".CRT$XPZ", ".CRT$XLB", ".CRT$XDU"};
static_assert(std::size(names) == Undefined);
// IMAGE_AUX_SYMBOL.Selection. Strong definitions must still conflict
// across translation units when packaged for linker garbage collection.
enum class Selection : uint8_t { Regular, NoDuplicates, Any, Associative = 5 };
struct Part {
  Section section;
  Segment segment;
  Selection selection = Selection::Regular;
  uint32_t align = 16;
  string_view name = names[section];
  int associated = 0;
  // Every DWORD of a RUNTIME_FUNCTION is an RVA relative to one
  // section contribution. Use section symbols, never weak aliases.
  vector<int> rvas;
  void rva(int index, uint32_t addend) {
    rvas.push_back(index);
    segment.u32(addend);
  }
  uint32_t relocations() const {
    return uint32_t(segment.refs.size() + rvas.size());
  }
  uint16_t relocation_count() const {
    return uint16_t(std::min(relocations(), 0xffffu));
  }
};
struct Location {
  int section = 0;
  uint32_t offset = 0;
};
// UNWIND_INFO version 1, no language handler. RBP addresses incoming
// arguments but the stack pointer is fixed throughout the body.
void unwind_info(Segment &out, X64Unwind frame) {
  auto size = frame.allocation;
  if (frame.prolog > 255 || size % 8 || frame.saved_gp > x64_preserved.size())
    fail("invalid Windows x64 frame");
  out.u8(1);
  out.u8(frame.prolog);
  int slots = !size ? 1 : size <= 128 ? 2 : size / 8 <= 65535 ? 3 : 4;
  out.u8(slots + frame.saved_gp);
  out.u8(0);
  // Unwind operations appear in reverse prologue order. Code offsets
  // point immediately past the instruction being reversed.
  if (size) {
    out.u8(frame.prolog);
    if (size <= 128)
      out.u8(((size / 8 - 1) << 4) | 2); // UWOP_ALLOC_SMALL
    else if (size / 8 <= 65535) {
      out.u8(1); // UWOP_ALLOC_LARGE, scaled
      out.u16(size / 8);
    } else {
      out.u8(0x11); // UWOP_ALLOC_LARGE, unscaled
      out.u32(size);
    }
  }
  for (unsigned j = frame.saved_gp; j; --j) {
    out.u8(frame.after_push[j - 1]);
    out.u8(x64_preserved[j - 1] << 4); // UWOP_PUSH_NONVOL
  }
  out.u8(1);
  out.u8(0x50); // UWOP_PUSH_NONVOL RBP
  out.align(4);
}
// A COFF selection applies to an entire section. Give each packaged
// definition its own contribution and rebase both symbols and fixups.
// Keep startup hooks, TLS templates and their ordered boundaries intact.
struct Layout {
  vector<Part> parts;
  std::unordered_map<string, Location> locations;
  void unwind(const Image &im) {
    if (im.unwind.empty())
      return;
    std::map<int, vector<const Symbol *>> groups;
    for (auto &s : im.symbols)
      if (s.section == Text && im.unwind.contains(s.offset))
        groups[locations.at(s.name).section].push_back(&s);
    for (auto &[text, functions] : groups) {
      // Associate both tables with the corresponding text contribution.
      bool packaged = parts[text - 1].selection != Selection::Regular;
      int parent = packaged ? text : 0;
      auto selection = packaged ? Selection::Associative : Selection::Regular;
      int records = int(parts.size()) + 1;
      Part xdata{RoData, {}, selection, 4, ".xdata", parent};
      Part pdata{RoData, {}, selection, 4, ".pdata", parent};
      std::ranges::sort(functions, {}, &Symbol::offset);
      for (auto s : functions) {
        auto begin = locations.at(s->name).offset;
        pdata.rva(text, begin);
        pdata.rva(text, begin + s->size);
        pdata.rva(records, xdata.segment.pos());
        unwind_info(xdata.segment, im.unwind.at(s->offset));
      }
      parts.push_back(std::move(xdata));
      parts.push_back(std::move(pdata));
    }
  }
  explicit Layout(const Image &im) {
    for (int k = 0; k < im.section_count(); ++k) {
      auto section = Section(k);
      auto &source = im.seg[section];
      if (k >= InitArray && source.data.empty())
        continue;
      uint32_t sec_align = std::max<uint32_t>(16, source.max_align);
      int primary = int(parts.size());
      parts.push_back({section, {}, Selection::Regular, sec_align});
      bool split =
          (section == Text && im.function_sections) ||
          ((section == Writable || section == RoData) && im.data_sections);
      vector<const Symbol *> items;
      for (auto &sym : im.symbols)
        if (sym.section == section)
          items.push_back(&sym);
      if (!split &&
          std::ranges::none_of(items, [](auto s) { return s->weak; })) {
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
        if (sym->weak || split) {
          index = int(parts.size());
          auto selection = sym->weak ? Selection::Any : Selection::NoDuplicates;
          parts.push_back({section, {}, selection, sec_align});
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
    unwind(im);
    if (!im.directives.empty()) {
      parts.push_back({RoData, {}, Selection::Regular, 1, ".drectve"});
      parts.back().segment.data = im.directives;
    }
    // Bytes::pos limits the complete object to 2 GiB, including the
    // section table. Bound its size before reserving the header space.
    if (parts.size() > (INT_MAX - 56) / 40)
      fail("COFF section table exceeds the object size limit");
  }
};
} // namespace
string coff(const Image &im) {
  Layout layout(im);
  Bytes out, strings, symbols;
  uint16_t machine = im.target.arch == Target::X64 ? 0x8664 : 0xaa64;
  int count = int(layout.parts.size());
  // The last 256 section numbers are reserved in ordinary COFF.
  // Count COMDATs and their associated unwind sections before choosing.
  bool big = count > 0xfeff;
  uint32_t width = big ? 20 : 18;
  if (big) {
    // ANON_OBJECT_HEADER_BIGOBJ, version 2, with no CLR metadata.
    out.u16(0);
    out.u16(0xffff);
    out.u16(2);
    out.u16(machine);
    out.u32(0);
    out.fixed("\xc7\xa1\xba\xd1\xee\xba\xa9\x4b"
              "\xaf\x20\xfa\xf6\x6a\xa4\xdc\xb8",
              16);
    out.pad(16);
    out.u32(count);
  } else {
    out.u16(machine);
    out.u16(uint16_t(count));
    out.u32(0);
  }
  auto table = out.pos();
  out.pad(8); // PointerToSymbolTable and NumberOfSymbols
  if (!big)
    out.pad(4);
  auto headers = out.pos();
  out.pad(count * 40);
  strings.u32(0);
  auto symbol = [&](string_view name, Location loc, uint16_t type,
                    uint8_t storage, uint8_t aux) {
    if (name.size() <= 8)
      symbols.fixed(name, 8);
    else {
      symbols.u32(0);
      symbols.u32(strings.cstr(name));
    }
    symbols.u32(loc.offset);
    if (big)
      symbols.u32(loc.section);
    else
      symbols.u16(uint16_t(loc.section));
    symbols.u16(type);
    symbols.u8(storage);
    symbols.u8(aux);
  };
  std::unordered_map<string, uint32_t> index;
  vector<uint32_t> section_symbols(count + 1);
  for (int i = 0; i < count; ++i) {
    auto &part = layout.parts[i];
    if (part.selection == Selection::Regular &&
        (im.unwind.empty() || (part.section != Text && part.name != ".xdata")))
      continue;
    auto &s = part.segment;
    section_symbols[i + 1] = symbols.pos() / width;
    symbol(part.name, {i + 1}, 0, 3, 1); // IMAGE_SYM_CLASS_STATIC
    symbols.u32(s.pos());
    symbols.u16(part.relocation_count());
    symbols.u16(0);
    symbols.u32(0);
    // The section definition keeps the two halves of Number on
    // opposite sides of Selection even in an IMAGE_AUX_SYMBOL_EX.
    int parent = part.associated ? part.associated : i + 1;
    symbols.u16(uint16_t(parent));
    symbols.u8(uint8_t(part.selection));
    symbols.u8(0);
    symbols.u16(uint16_t(parent >> 16));
    if (big)
      symbols.pad(2);
  }
  for (auto &s : im.symbols) {
    index[s.name] = symbols.pos() / width;
    // A COMDAT coalesces matching inline definitions. A strong definition
    // in another unit must also take precedence over a weak fallback, such
    // as the empty hook for an external thread variable.
    bool fallback = s.weak && s.section == Text;
    if (fallback) {
      symbol(s.name, {}, 0, 105, 1); // IMAGE_SYM_CLASS_WEAK_EXTERNAL
      symbols.u32(index[s.name] + 2);
      // SEARCH_LIBRARY lets a real definition in an archive satisfy
      // an optional reference. SEARCH_ALIAS also redirects strong
      // references in other objects and can suppress archive lookup.
      symbols.u32(s.library_fallback ? 2 : 3);
      symbols.pad(width - 8);
    }
    auto loc =
        s.section == Undefined ? Location{} : layout.locations.at(s.name);
    if (fallback)
      symbol((s.library_fallback ? ".fallback." : ".weak.") + s.name, loc, 0x20,
             2, 0);
    else
      symbol(s.name, loc, s.section == Text ? 0x20 : 0, s.local ? 3 : 2, 0);
  }
  for (int i = 0; i < count; ++i) {
    auto &part = layout.parts[i];
    auto &s = part.segment;
    out.align(part.align);
    uint32_t start = out.pos();
    out.data += s.data;
    uint32_t reloc = out.pos();
    auto relocations = part.relocations();
    bool overflow = relocations >= 0xffff;
    if (overflow) {
      out.u32(relocations + 1);
      out.pad(6);
    }
    for (uint32_t j = 0; j < part.rvas.size(); ++j) {
      out.u32(j * 4);
      out.u32(section_symbols.at(part.rvas[j]));
      out.u16(3); // IMAGE_REL_AMD64_ADDR32NB
    }
    for (auto &r : s.refs) {
      out.u32(r.offset);
      out.u32(index.at(r.symbol));
      out.u16(kind(im.target, r.kind));
      if (r.addend) {
        if (r.kind != Absolute && r.kind != ImageRelative32)
          fail("nonzero COFF instruction addend");
        out.patch(start + r.offset, r.addend,
                  r.kind == ImageRelative32 ? 4 : 8);
      }
    }
    Bytes hdr;
    hdr.fixed(part.name, 8);
    hdr.pad(8);
    hdr.u32(s.pos());
    hdr.u32(s.pos() ? start : 0);
    hdr.u32(relocations ? reloc : 0);
    hdr.u32(0);
    hdr.u16(part.relocation_count());
    hdr.u16(0);
    uint32_t align_bits = (std::countr_zero(part.align) + 1u) << 20;
    uint32_t flags = part.section == Text     ? (0x60000020 | align_bits)
                     : part.section == RoData ? (0x40000040 | align_bits)
                                              : (0xc0000040 | align_bits);
    if (part.section == InitArray || part.section == FiniArray ||
        part.section == ThreadCallbacks || part.section == ThreadInitializers ||
        (part.section >= InitStart && part.section <= FiniEnd))
      flags = 0x40400040;
    if (part.name == ".drectve")
      flags = align_bits | 0xa00; // IMAGE_SCN_LNK_INFO | IMAGE_SCN_LNK_REMOVE
    if (part.selection != Selection::Regular)
      flags |= 0x00001000;
    hdr.u32(flags | (overflow ? 0x01000000 : 0));
    out.data.replace(headers + 40 * i, 40, hdr.data);
  }
  out.patch(table, out.pos());
  out.patch(table + 4, symbols.pos() / width);
  strings.patch(0, strings.pos());
  if (symbols.data.size() + strings.data.size() > INT_MAX - out.pos())
    fail("object exceeds the 2 GiB limit");
  out.data += symbols.data;
  out.data += strings.data;
  return std::move(out.data);
}
} // namespace cf::backend
