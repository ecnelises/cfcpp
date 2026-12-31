#pragma once
#include "ir/ir.hpp"
#include <array>
#include <map>

namespace cf::backend {
using ir::Function;
using ir::Inst;
using ir::Module;
using ir::Type;

// Keep Mach-O objects, textual assembly and ld's platform version in sync.
inline constexpr uint32_t macos_major = 11;

// Object writers and encoders always operate in target byte order. No host
// executable-format structs, host ABI bit fields or unaligned word accesses.
struct Bytes {
  string data;
  uint32_t pos() const;
  void u8(uint8_t x) { data += char(x); }
  void u16(uint16_t x) {
    u8(uint8_t(x));
    u8(uint8_t(x >> 8));
  }
  void u32(uint32_t x) {
    u16(uint16_t(x));
    u16(uint16_t(x >> 16));
  }
  void u64(uint64_t x) {
    u32(uint32_t(x));
    u32(uint32_t(x >> 32));
  }
  void pad(size_t count) { data.append(count, '\0'); }
  void align(size_t n) { pad(align_up(pos(), n) - pos()); }
  void fixed(string_view s, size_t width);
  uint32_t cstr(string_view s) {
    auto at = pos();
    data += s;
    u8(0);
    return at;
  }
  void patch(size_t offset, uint64_t value, int size = 4);
};
enum Section {
  Text,
  RoData,
  Writable,
  InitArray,
  FiniArray,
  ThreadData,
  ThreadVars,
  ThreadStart,
  ThreadEnd,
  InitStart,
  InitEnd,
  FiniStart,
  FiniEnd,
  ThreadCallbacks,
  ThreadInitializers,
  Undefined
};
enum Reloc {
  Absolute,
  CallTarget,
  Pc32,
  Page,
  PageOff,
  GotPage,
  GotPageOff,
  Hi20,
  Lo12,
  ThreadOff32,
  ThreadHi,
  ThreadLo,
  ThreadAdd,
  TlvPage,
  TlvPageOff,
  SectionOff32,
  SectionHi,
  SectionLo,
  ImageRelative32
};
struct Reference {
  uint32_t offset;
  Reloc kind;
  string symbol;
  int64_t addend;
};
struct Symbol {
  string name;
  Section section;
  uint32_t offset = 0, size = 0;
  bool local = false, weak = false;
  bool library_fallback = false;
};
struct Segment : Bytes {
  vector<Reference> refs;
  std::map<uint32_t, string> notes;
  uint32_t max_align = 16;
  void ref(Reloc kind, string symbol, int64_t addend = 0) {
    refs.push_back({pos(), kind, std::move(symbol), addend});
  }
};
// Nonvolatile integer registers common to the two x64 ABIs, in the
// order they are saved after RBP. Leave the incoming registers intact.
inline constexpr std::array<int, 5> x64_preserved{3, 12, 13, 14, 15};

// Code offsets are recorded at emission, before COFF text splitting.
struct X64Unwind {
  uint32_t prolog;
  uint32_t allocation;
  uint8_t saved_gp = 0;
  std::array<uint8_t, x64_preserved.size()> after_push{};
};
struct Image {
  Target target;
  std::array<Segment, Undefined> seg;
  int section_count() const {
    for (int i = Undefined - 1; i >= InitArray; --i)
      if (!seg[i].data.empty())
        return i + 1;
    return 3;
  }
  vector<Symbol> symbols;
  std::map<uint32_t, X64Unwind> unwind;
  std::set<string> dll_imports;
  string directives;
  bool listing = false;
  bool function_sections = false, data_sections = false;
  void finish();
  string object() const;
  string assembly() const;
};

Image generate(const Module &m, bool listing = false);
Image startup(Target t, bool tls);
Image windows_startup(Target t, bool hosted, bool arguments);
string elf(const Image &im);
string coff(const Image &im);
string macho(const Image &im);

struct Param {
  int reg = -1;
  int stack = 0;
  bool fp = false;
  int width = 8;
  // For register HVAs the mask can have holes after scalar arguments
  // reserve their positional registers. The callee needs a private home.
  unsigned lanes = 0;
  Type element = ir::Void;
  int vector_bytes = 0;
  int element_size() const {
    return vector_bytes ? vector_bytes : ir::size(element);
  }
  int padding() const { return vector_bytes > 16 ? vector_bytes - 16 : 0; }
  int home = 0;
};
struct Signature {
  vector<Param> args;
  int stack = 0, gp = 0, fp = 0;
  Signature(Target t, const vector<Type> &args, int variadic = 0,
            const ir::VectorCall &cc = {});
};
struct Frame {
  const Function &fn;
  Target target;
  Signature incoming;
  vector<Type> types;
  vector<int> value, object;
  // A block-local x64 value can live in a scratch GP register. An
  // inexpensive constant or stack address can instead be reconstructed
  // from its defining instruction at each use, even in another block.
  vector<int8_t> registers;
  vector<int> rematerialize;
  uint8_t saved_gp = 0;
  int bytes = 0;
  int register_save = -1;
  int incoming_save = 0;
  Frame(const Function &f, Target t);
  Signature call(const Inst &x) const;
  void assign_x64(const vector<int> &last, const vector<bool> &permanent);
};
struct Encoder {
  Image &image;
  Segment &out;
  Target target;
  Frame frame;
  const vector<Type> &types;
  std::unordered_map<int, uint32_t> labels;
  vector<std::pair<uint32_t, int>> branches;
  Encoder(Image &im, const Function &f)
      : image(im), out(im.seg[Text]), target(im.target), frame(f, im.target),
        types(frame.types) {}
  void note(const Inst &x);
};
void x64(Image &im, const Function &f);
void arm64(Image &im, const Function &f);
void rv64(Image &im, const Function &f);
} // namespace cf::backend
