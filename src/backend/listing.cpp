#include "backend/backend.hpp"
#include <algorithm>
#include <cctype>

namespace cf::backend {
using namespace ir;

// Assembly can be round-tripped even on a host with no cross-assembler.
// Preserve the exact bytes of non-relocating instructions and reconstruct
// symbolic operands at relocation sites. Annotate boundaries with typed IR.
string Image::assembly() const {
  bool darwin = target.os == Target::Darwin, win = target.os == Target::Windows;
  string comment = target.arch == Target::ARM64 ? " // " : " # ";
  string text;
  if (darwin) {
    auto version = to_string(macos_major) + ", 0";
    text +=
        ".build_version macos, " + version + " sdk_version " + version + "\n";
  }
  auto sym = [&](const string &name) {
    auto s = target.symbol(name);
    if (std::ranges::any_of(s, [](unsigned char c) {
          return !std::isalnum(c) && c != '.' && c != '_' && c != '$';
        }))
      return quote(s);
    return s;
  };
  for (int i = 0; i < section_count(); ++i) {
    auto &s = seg[i];
    if (s.data.empty())
      continue;
    if (i == ThreadData)
      text += darwin ? ".section __DATA,__thread_data,thread_local_regular\n"
              : win  ? ".section .tls$CF,\"dw\"\n"
                     : ".section .tdata,\"awT\",%progbits\n";
    else if (i == ThreadVars)
      text += ".section __DATA,__thread_vars,thread_local_variables\n";
    else if (i == ThreadCallbacks)
      text += ".section .CRT$XLB,\"dr\"\n";
    else if (i == ThreadInitializers)
      text += ".section .CRT$XDU,\"dr\"\n";
    else if (i == ThreadStart || i == ThreadEnd)
      text += i == ThreadStart ? ".section .tls,\"dw\"\n"
                               : ".section .tls$ZZZ,\"dw\"\n";
    else if (i >= InitArray) {
      text +=
          darwin ? (i == InitArray
                        ? ".section __DATA,__mod_init_func,mod_init_funcs\n"
                        : ".section __DATA,__mod_term_func,mod_term_funcs\n")
          : win
              ? (i == InitArray ? ".section .CRT$XCU,\"dr\"\n"
                                : ".section .CRT$XPU,\"dr\"\n")
              : (i == InitArray ? ".section .init_array,\"aw\",%init_array\n"
                                : ".section .fini_array,\"aw\",%fini_array\n");
    } else
      text += i == 0   ? ".text\n"
              : i == 2 ? ".data\n"
              : darwin ? (s.refs.empty() ? ".section __TEXT,__const\n"
                                         : ".section __DATA,__const\n")
              : win    ? ".section .rdata,\"dr\"\n"
                       : ".section .rodata\n";
    text += i == InitArray || i == FiniArray || i == ThreadVars ||
                    i == ThreadCallbacks || i == ThreadInitializers
                ? ".p2align 3\n"
                : ".p2align 4\n";
    std::map<uint32_t, string> labels;
    std::map<uint32_t, const Reference *> refs;
    for (auto &def : symbols)
      if (def.section == i) {
        auto n = sym(def.name);
        string prefix;
        if (!def.local) {
          prefix += (def.weak && !darwin ? ".weak " : ".globl ") + n + "\n";
          if (def.weak && darwin)
            prefix += ".weak_definition " + n + "\n";
        }
        if (!win && !darwin && def.size) {
          prefix += ".type " + n +
                    (i == 0            ? ", %function\n"
                     : i == ThreadData ? ", %tls_object\n"
                                       : ", %object\n");
          prefix += ".size " + n + ", " + to_string(def.size) + "\n";
        }
        if (i == Text && unwind.contains(def.offset)) {
          auto info = unwind.at(def.offset);
          prefix += ".seh_proc " + n + "\n";
          labels[def.offset + 1] += "  .seh_pushreg %rbp\n";
          auto &end = labels[def.offset + info.prolog];
          if (info.allocation)
            end += "  .seh_stackalloc " + to_string(info.allocation) + "\n";
          end += "  .seh_endprologue\n";
          labels[def.offset + def.size].insert(0, ".seh_endproc\n");
        }
        labels[def.offset] += prefix + n + ":\n";
      }
    for (auto &ref : s.refs)
      refs.emplace(ref.offset, &ref);
    for (uint32_t off = 0; off < s.pos();) {
      if (labels.contains(off))
        text += labels.at(off);
      if (s.notes.contains(off))
        text += comment + s.notes.at(off) + "\n";
      if (refs.contains(off)) {
        auto &ref = *refs.at(off);
        auto n = sym(ref.symbol);
        auto add = ref.addend ? string(ref.addend > 0 ? "+" : "") +
                                    to_string(ref.addend)
                              : "";
        switch (ref.kind) {
        case Absolute:
          text += "  .quad " + n + add + "\n";
          off += 8;
          break;
        case ImageRelative32:
          text += "  .rva " + n + add + "\n";
          off += 4;
          break;
        case Pc32:
          text += "  .long " + n + " - . - 4\n";
          off += 4;
          break;
        case CallTarget:
          if (target.arch == Target::X64)
            text += "  .long " + n + " - . - 4\n";
          else if (target.arch == Target::ARM64)
            text += "  bl " + n + "\n";
          else
            text += "  call " + n + "\n";
          off += target.arch == Target::RV64 ? 8 : 4;
          break;
        case TlvPage:
          text += "  adrp x0, " + n + "@TLVPPAGE\n";
          off += 4;
          break;
        case TlvPageOff:
          text += "  ldr x0, [x0, " + n + "@TLVPPAGEOFF]\n";
          off += 4;
          break;
        case ThreadOff32:
        case SectionOff32:
          text += "  .long " + n +
                  (ref.kind == ThreadOff32 ? "@TPOFF\n" : "@SECREL32\n");
          off += 4;
          break;
        case SectionHi:
        case SectionLo:
          text += "  add x9, x9, :secrel_" +
                  string(ref.kind == SectionHi ? "hi12:" : "lo12:") + n + "\n";
          off += 4;
          break;
        case ThreadHi:
        case ThreadLo: {
          bool high = ref.kind == ThreadHi;
          if (target.arch == Target::RV64)
            text += string(high ? "  lui t0, %tprel_hi("
                                : "  addi t0, t0, %tprel_lo(") +
                    n + ")\n";
          else
            text += "  add x9, x9, :tprel_" +
                    string(high ? "hi12:" : "lo12_nc:") + n + "\n";
          off += 4;
          break;
        }
        case ThreadAdd:
          text += "  add t0, t0, tp, %tprel_add(" + n + ")\n";
          off += 4;
          break;
        case GotPage:
          text += "  adrp x9, " + n + "@GOTPAGE\n";
          off += 4;
          break;
        case GotPageOff:
          text += "  ldr x9, [x9, " + n + "@GOTPAGEOFF]\n";
          off += 4;
          break;
        case Page:
          text += "  adrp x9, " + n + (darwin ? "@PAGE\n" : "\n");
          off += 4;
          break;
        case PageOff:
          text += "  add x9, x9, " + (darwin ? n + "@PAGEOFF" : ":lo12:" + n) +
                  "\n";
          off += 4;
          break;
        case Hi20:
          text += "  auipc t0, %pcrel_hi(" + n + ")\n";
          off += 4;
          break;
        case Lo12:
          text += "  addi t0, t0, %pcrel_lo(" + n + ")\n";
          off += 4;
          break;
        }
      } else {
        text += "  .byte ";
        for (int j = 0; j < 12 && off < s.pos(); ++j) {
          if (j && (refs.contains(off) || labels.contains(off) ||
                    s.notes.contains(off)))
            break;
          if (j)
            text += ", ";
          text += "0x" + hex_bytes(string_view(s.data).substr(off++, 1));
        }
        text += '\n';
      }
    }
    if (i == Text && !unwind.empty() && labels.contains(s.pos()))
      text += labels.at(s.pos());
  }
  if (!directives.empty())
    text += ".section .drectve,\"yn\"\n  .ascii " + quote(directives) + "\n";
  if (target.os == Target::Linux)
    text += ".section .note.GNU-stack,\"\",%progbits\n";
  if (target.arch == Target::RV64)
    text = ".option norvc\n.option norelax\n" + text;
  return text;
}
} // namespace cf::backend
