#pragma once
#include "base/base.hpp"
#include "base/lifetime.hpp"
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <span>
#include <unordered_map>

namespace cf::ir {
enum Type { Void, Bool, I8, U8, I16, U16, I32, U32, I64, U64, Ptr, F32, F64 };
string_view name(Type t);
Type parse_type(string_view s);
constexpr bool floating(Type t) { return t == F32 || t == F64; }
constexpr bool unsigned_integer(Type t) {
  return t == U8 || t == U16 || t == U32 || t == U64;
}
constexpr bool sign(Type t) {
  return t == I8 || t == I16 || t == I32 || t == I64;
}
constexpr int size(Type t) {
  switch (t) {
  case Void:
    return 0;
  case Bool:
  case I8:
  case U8:
    return 1;
  case I16:
  case U16:
    return 2;
  case I32:
  case U32:
  case F32:
    return 4;
  default:
    return 8;
  }
}
uint64_t normalize(uint64_t value, Type type);
enum Op {
  Nop,
  Label,
  Arg,
  Const,
  Alloc,
  Addr,
  ThreadAddr,
  Load,
  Store,
  Copy,
  Fill,
  Cast,
  Neg,
  Sqrt,
  Clz,
  Ctz,
  Popcount,
  Not,
  Add,
  Sub,
  Mul,
  Div,
  Mod,
  BitAnd,
  BitOr,
  BitXor,
  Shl,
  Shr,
  Eq,
  Ne,
  Lt,
  Le,
  Gt,
  Ge,
  Call,
  Indirect,
  BitCast,
  AtomicLoad,
  AtomicStore,
  AtomicExchange,
  AtomicCompare,
  AtomicFence,
  FenvGet,
  FenvSet,
  SaveContext,
  Breakpoint,
  VaStart,
  VaArg,
  VaCopy,
  VaEnd,
  End,
  LoadBits,
  StoreBits,
  Freeze,
  Bounds,
  Packed,
  UnionField,
  UnionActivate,
  Distance,
  Guard,
  Jump,
  Branch,
  Ret,
  RestoreContext,
  // A Microsoft x64 leaf thunk. Adjust a pointer parameter by imm and
  // transfer all arguments, including the unnamed ones, to symbol.
  AdjustThis,
  Trap,
  FrameAddress,
  // Write EAX, EBX, ECX, EDX to the buffer addressed by operand 0.
  // Operands 1 and 2 supply the leaf and subleaf for the target CPU.
  X86Cpuid,
  // RDTSC returns EDX:EAX. A pointer operand selects RDTSCP and
  // receives the 32-bit IA32_TSC_AUX value from ECX.
  X86Timestamp,
  X86Hint
};
enum class X86HintKind { Barrier, Nop, Pause, LFence, SFence, MFence };
string_view name(Op op);
Op parse_op(string_view s);
inline bool terminal(Op op) { return op >= Jump && op <= Trap; }
inline bool atomic(Op op) { return op >= AtomicLoad && op <= AtomicFence; }
inline bool binary(Op op) { return op >= Add && op <= Ge; }
inline bool comparison(Op op) { return op >= Eq && op <= Ge; }
// These instructions read the dynamic rounding mode or can set sticky
// exception flags, even when the computed value itself is unused.
inline bool floating_effect(Op op, Type from, Type to) {
  if (op == Cast)
    return from != to && (floating(from) || floating(to));
  return floating(from) && (op == Sqrt || binary(op));
}
// CFIR represents SIMD values and homogeneous vector aggregates (HVAs)
// by addresses. A direct vector argument reserves its positional register
// before HVAs are assigned lanes. A register result's destination is a
// CFIR-only argument and takes no physical argument slot.
struct HVA {
  int parameter;
  Type element;
  int count;
  bool result = false;
  int vector_bytes =
      0; // Nonzero for a full SIMD register, with element == Void.
  bool positional = false;
  bool operator==(const HVA &) const = default;
};
struct VectorCall {
  VectorCall() = default;
  explicit VectorCall(vector<HVA> fields, bool extended = true)
      : layout(std::make_shared<const Layout>(
            Layout{std::move(fields), extended})) {}
  explicit operator bool() const { return bool(layout); }
  // Ordinary Windows x64 also returns a direct SIMD value in register
  // zero, but has just four positional register slots and allows varargs.
  bool extended() const { return layout && layout->extended; }
  bool operator==(const VectorCall &other) const {
    return layout == other.layout ||
           (layout && other.layout && *layout == *other.layout);
  }
  std::span<const HVA> aggregates() const {
    if (layout)
      return layout->fields;
    return {};
  }
  bool register_result() const {
    return layout && !layout->fields.empty() && layout->fields.front().result;
  }

private:
  struct Layout {
    vector<HVA> fields;
    bool extended;
    bool operator==(const Layout &) const = default;
  };
  std::shared_ptr<const Layout> layout;
};
struct Inst {
  Op op = Nop;
  Type type = Void;
  int dst = 0;
  vector<int> args;
  int64_t imm = 0;
  int extra = 0;
  string symbol;
  Loc loc;
  bool vol = false;
  // The IR representation alone cannot distinguish long from long long
  // on LP64 or identify a pointee type for a checked va_arg.
  vector<string> variadic_types;
  // Only checked unsigned ordinary character and std::byte loads may
  // carry an uninitialized value through the operations in [basic.indet].
  bool byte_transfer = false;
  // Optional observations on a live checked module. Not serialized in CFIR.
  bool return_read = false;
  uint32_t range_site = 0;
  uint32_t exception_site = 0;
  uint32_t order_site = 0;
  uint32_t excluded_call = 0;
  // [intro.memory] Distance from the addressed allocation unit to the
  // start of the bit-field group, and its full extent in bytes.
  uint32_t bit_group_back = 0, bit_group_bytes = 0;
  // Calling conventions belong to the call site too. An indirect call
  // has no symbol from which a back end could recover the signature.
  VectorCall vector_call;

  // Labels occupy a positive int in every consumer. Do not let a
  // malformed 64-bit immediate alias an existing label by truncation.
  int label() const { return std::in_range<int>(imm) ? int(imm) : 0; }
};
struct Function {
  string name;
  Type result = Void;
  vector<Type> params;
  vector<Inst> code;
  bool local = false;
  bool weak = false;
  // COFF weak external that searches archives before using this body.
  // A strong reference from another unit still requires a definition.
  bool library_fallback = false;
  bool variadic = false;
  VectorCall vector_call;
  bool constant = false;
  // +1 and -1 are process initialization and termination. A Microsoft
  // x64 TLS initializer runs once per thread through the SDK's XD list.
  static constexpr int thread_startup = 2;
  int startup = 0;
  bool library = false; // Attribute preconditions to the enclosing user call.
  // Indirect calls must select the initial storage category before the
  // caller constructs a by-value class parameter in its argument slot.
  vector<int> indeterminate_params;
  // Optional side table for live VM observations, indexed from one.
  // Instructions keep their original operands and execution cost.
  struct ExceptionSite {
    ExceptionAction action;
    string type;
    Loc location;
  };
  vector<ExceptionSite> exception_sites;
  // The producer permits substituting this local or ODR-equivalent
  // definition at direct call sites. Absent in legacy CFIR.
  bool inline_candidate = false;
  int max_id() const;
  vector<Type> types() const;
  std::unordered_map<int, int> labels() const;
};
// A union path on a constant relocation is relative to its target symbol.
// A static object's activity map uses offsets in that object's own bytes.
struct UnionState {
  int offset;
  string type;
  int extent, index;
  bool subobject = false;
};
struct UnionLayout {
  struct Field {
    string name;
    int size;
    bool implicit;
    vector<int> common;
    // Additional readable low bits after the last whole byte of a
    // common sequence. Older cfcpp.ir/1 images omit this vector.
    vector<int> common_tail;
    // Array members can contain independently live elements in C++26.
    // A nested array uses the stride of its innermost elements.
    int element_size = 0;
    // Optional on older images. Types are keys in Module::occupants.
    string type, element_type;
    // Name of the scalar element of a one-dimensional array. Only
    // these implicit-lifetime elements have candidate set analysis.
    string scalar_element;
    bool operator==(const Field &) const = default;
  };
  int size;
  vector<Field> fields;
  bool operator==(const UnionLayout &) const = default;
};
// Each ordinary member or array of ordinary members describes one
// range. Repeated elements share a stride, even in very large arrays.
struct MemberLayout {
  struct Field {
    int offset, size, stride;
    string type;
    bool storage = false;
    bool operator==(const Field &) const = default;
  };
  int size;
  vector<Field> fields;
  bool operator==(const MemberLayout &) const = default;
};
struct Fixup {
  int offset;
  string symbol;
  int64_t addend = 0;
  // Optional half-open subobject range, relative to the symbol.
  int64_t lo = 0, hi = -1;
  vector<UnionState> path;
  // Used only between constant evaluations. Final lowering drops the tag.
  string erased_type;
  int packing = 0;
  // A COFF RVA is an integer, not a pointer with subobject provenance.
  bool rva = false;
  // Request the callable entry supplied by a COFF import library. Direct
  // calls and ordinary address loads still go through the import slot.
  bool import_thunk = false;
  // An embedded base can occupy fewer bytes than its pointer stride.
  int base_stride = 0;
  int width() const { return rva ? 4 : 8; }
};
struct Data {
  string name;
  string bytes;
  int align = 1;
  bool local = false;
  bool readonly = false;
  vector<Fixup> fixups;
  bool weak = false;
  vector<UnionState> active;
  // One bit per object bit. Only needed for const objects containing
  // mutable members. An empty mask protects the complete representation.
  string mutable_bits;
  // Optional VM lifetime map. Inactive bytes remain distinct from
  // zero-initialized storage across a constant image round trip.
  string inactive;
  bool thread_storage = false;
  bool unknown_binding = false;
  bool unknown_bound = false;
};
struct Module {
  Target target{Target::VM, Target::Virtual};
  Dialect dialect;
  vector<Function> functions;
  vector<Data> data;
  std::map<string, UnionLayout, std::less<>> unions;
  // Type identity followed by the possible subobject types at offset
  // zero, all ignoring cv-qualifiers as required by [ptr.launder].
  std::map<string, vector<string>, std::less<>> occupants;
  // Optional direct member layouts for [intro.object] storage reuse.
  std::map<string, MemberLayout, std::less<>> members;
  // Windows x64 import address slots and exported definitions. Keep
  // source symbols in instructions until platform instruction selection.
  std::set<string> dll_imports, dll_exports;
  Json json() const;
  static Module parse(const Json &);
  void verify() const;
};
struct Builder {
  Function &fn;
  int id = 0;
  int label_id = 0;
  Loc loc;
  int emit(Op op, Type type = Void, vector<int> args = {}, int64_t imm = 0,
           int extra = 0, string symbol = {});
  int literal(uint64_t n, Type t = I32) {
    return emit(Const, t, {}, int64_t(n));
  }
  int alloc(int size, int align) { return emit(Alloc, Ptr, {}, size, align); }
  int label() { return ++label_id; }
  void mark(int target) { emit(Label, Void, {}, target); }
  bool ended() const { return !fn.code.empty() && terminal(fn.code.back().op); }
  void jump(int target) {
    if (!ended())
      emit(Jump, Void, {}, target);
  }
  void branch(int cond, int yes, int no) {
    emit(Branch, Void, {cond}, yes, no);
  }
};
struct Block {
  int begin = 0, end = 0;
  vector<int> pred, succ;
  bool live = false;
  int idom = -1;
};
struct Graph {
  vector<Block> blocks;
  vector<int> which;
  explicit Graph(const Function &fn);
  bool dominates(int a, int b) const;
};
std::optional<uint64_t> evaluate(Op op, Type from, Type to, uint64_t a,
                                 uint64_t b = 0, bool strict = false);
Module merge(vector<Module> units);
void wrap_main(Module &m);
void optimize(Module &m, int level);
Json analyze(const Module &m);
} // namespace cf::ir
