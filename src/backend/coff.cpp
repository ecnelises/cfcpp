#include "backend/backend.hpp"
#include <algorithm>

namespace cf::backend {
namespace {
uint16_t kind(Target t, Reloc r) {
    if (t.arch == Target::X64) {
        if (r == Absolute) return 1; // IMAGE_REL_AMD64_ADDR64
        if (r == CallTarget || r == Pc32) return 4;
    } else {
        if (r == Absolute) return 14; // IMAGE_REL_ARM64_ADDR64
        if (r == CallTarget) return 3;
        if (r == Page) return 4;
        if (r == PageOff) return 6;
    }
    fail("unsupported COFF relocation");
}
} // namespace
string coff(const Image& im) {
    Bytes out, names, symbols;
    out.u16(im.target.arch == Target::X64 ? 0x8664 : 0xaa64);
    int count = im.sectionCount();
    out.u16(count);
    out.u32(0);
    out.u32(0);
    out.u32(im.symbols.size());
    out.u16(0);
    out.u16(0);
    out.pad(count * 40);
    names.u32(0);
    std::unordered_map<string, uint32_t> index;
    for (auto& s : im.symbols) {
        index[s.name] = symbols.pos() / 18;
        if (s.name.size() <= 8)
            symbols.fixed(s.name, 8);
        else {
            symbols.u32(0);
            symbols.u32(names.cstr(s.name));
        }
        symbols.u32(s.offset);
        symbols.u16(s.section == Undefined ? 0 : int(s.section) + 1);
        symbols.u16(s.section == Text ? 0x20 : 0);
        symbols.u8(s.local ? 3 : 2);
        symbols.u8(0);
    }
    for (int i = 0; i < count; ++i) {
        auto& s = im.seg[i];
        out.align(16);
        uint32_t start = out.pos();
        out.data += s.data;
        uint32_t reloc = out.pos();
        bool overflow = s.refs.size() >= 0xffff;
        if (overflow) {
            out.u32(s.refs.size() + 1);
            out.pad(6);
        }
        for (auto& r : s.refs) {
            out.u32(r.offset);
            out.u32(index.at(r.symbol));
            out.u16(kind(im.target, r.kind));
            if (r.addend) {
                if (r.kind != Absolute) fail("nonzero COFF instruction addend");
                out.patch(start + r.offset, r.addend, 8);
            }
        }
        Bytes hdr;
        constexpr string_view sections[] = {".text", ".rdata", ".data", ".CRT$XCU", ".CRT$XPU"};
        hdr.fixed(sections[i], 8);
        hdr.pad(8);
        hdr.u32(s.pos());
        hdr.u32(s.pos() ? start : 0);
        hdr.u32(s.refs.empty() ? 0 : reloc);
        hdr.u32(0);
        hdr.u16(overflow ? 0xffff : s.refs.size());
        hdr.u16(0);
        uint32_t flags = i == 0 ? 0x60500020 : i == 1 ? 0x40500040 : 0xc0500040;
        if (i >= InitArray) flags = 0x40400040;
        hdr.u32(flags | (overflow ? 0x01000000 : 0));
        out.data.replace(20 + 40 * i, 40, hdr.data);
    }
    out.patch(8, out.pos());
    names.patch(0, names.pos());
    out.data += symbols.data;
    out.data += names.data;
    return std::move(out.data);
}
} // namespace cf::backend
