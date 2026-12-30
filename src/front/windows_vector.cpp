#include "front/lower.hpp"

namespace cf::front {
namespace {
// A similarly named aggregate must not change the meaning of a C call.
// Require the integer intrinsic type and its actual representation.
bool integer_vector(Ty type, int width) {
  return type->object() && type->record->intrin_type &&
         type->record->name == (width == 16 ? "__m128i" : "__m256i") &&
         type->size() == width && type->align() == width &&
         type->record->destructor.trivial;
}
} // namespace

// The caller has resolved an undefined, non-variadic Microsoft C
// declaration and evaluated each argument once. An aggregate result
// always has a destination, even when the ABI returns it in a register.
std::optional<int> Lower::windows_vector(string_view name, Ty result,
                                         const Types &params,
                                         const vector<int> &args) {
  auto &ty = ctx.types;
  if (name.starts_with("_BitScan")) {
    bool reverse = name == "_BitScanReverse" || name == "_BitScanReverse64";
    if (!reverse && name != "_BitScanForward" && name != "_BitScanForward64")
      return std::nullopt;
    bool wide = name.ends_with("64");
    if (result != ty[K::UChar] || params.size() != 2 ||
        params[0] != ty.ptr(ty[K::ULong]) ||
        params[1] != ty[wide ? K::ULLong : K::ULong])
      return std::nullopt;
    auto bits = wide ? ir::U64 : ir::U32;
    int any = b.emit(ir::Ne, ir::Bool, {args[1], b.literal(0, bits)});
    int scan = b.label(), end = b.label();
    b.branch(any, scan, end);
    b.mark(scan);
    int count = b.emit(reverse ? ir::Clz : ir::Ctz, bits, {args[1]});
    if (reverse)
      count = b.emit(ir::Sub, bits, {b.literal(wide ? 63 : 31, bits), count});
    b.emit(ir::Store, ir::Void, {args[0], cast(count, bits, ir::U32)});
    b.jump(end);
    b.mark(end);
    return cast(any, ir::Bool, ir::U8);
  }

  int width = name.starts_with("_mm256_") ? 32
              : name.starts_with("_mm_")  ? 16
                                          : 0;
  if (!width)
    return std::nullopt;
  name.remove_prefix(width == 16 ? 4 : 7);
  auto matches = [=](string_view small, string_view large) {
    return name == (width == 16 ? small : large);
  };
  // Implement the lane semantics with portable CFIR. Loading a vector
  // from an unaligned address uses byte copies. Subsequent typed loads
  // always use the aligned, caller-owned parameter or result buffers.
  if (params.size() == 1 && integer_vector(params[0], width)) {
    int src = args.back();
    if (width == 16 && ((name == "cvtsi128_si32" && result == ty[K::Int]) ||
                        (name == "cvtsi128_si64" && result == ty[K::LLong])))
      return b.emit(ir::Load, result->ir_type(), {src});
    if (name == "movemask_epi8" && result == ty[K::Int]) {
      // Select each byte's sign bit, then pack them into the top byte
      // of a 64-bit product in little-endian lane order.
      int mask = b.literal(0, ir::U32);
      for (int i = 0; i < width; i += 8) {
        int word = b.emit(ir::Load, ir::U64, {offset(src, i)});
        int signs = b.emit(ir::BitAnd, ir::U64,
                           {word, b.literal(0x8080808080808080ULL, ir::U64)});
        int product =
            b.emit(ir::Mul, ir::U64,
                   {signs, b.literal(0x0002040810204081ULL, ir::U64)});
        int high = b.emit(ir::Shr, ir::U64, {product, b.literal(56, ir::U64)});
        int part = cast(high, ir::U64, ir::U32);
        if (i)
          part = b.emit(ir::Shl, ir::U32, {part, b.literal(i, ir::U32)});
        mask = b.emit(ir::BitOr, ir::U32, {mask, part});
      }
      return cast(mask, ir::U32, ir::I32);
    }
  }
  if (result == ty[K::Void] && params.size() == 2 &&
      integer_vector(params[1], width) && params[0] == ty.ptr(params[1])) {
    bool low = width == 16 && name == "storel_epi64";
    if (low || matches("storeu_si128", "storeu_si256") ||
        matches("store_si128", "store_si256")) {
      b.emit(ir::Copy, ir::Void, {args[0], args[1]}, low ? 8 : width);
      return 0;
    }
  }
  if (!integer_vector(result, width) || args.size() != params.size() + 1)
    return std::nullopt;
  int dst = args[0];
  auto clear = [&] {
    b.emit(ir::Fill, ir::Void, {dst, b.literal(0, ir::U8)}, width);
  };
  if (params.empty() && matches("setzero_si128", "setzero_si256")) {
    clear();
    return dst;
  }
  if (params.size() == 1) {
    int src = args[1];
    bool low = width == 16 && name == "loadl_epi64";
    if ((low || matches("loadu_si128", "loadu_si256") ||
         matches("load_si128", "load_si256")) &&
        params[0] == ty.ptr(ty.qualify(result, true))) {
      b.emit(ir::Copy, ir::Void, {dst, src}, low ? 8 : width);
      if (low)
        b.emit(ir::Store, ir::Void, {offset(dst, 8), b.literal(0, ir::U64)});
      return dst;
    }
    if (width == 16 &&
        ((name == "cvtsi32_si128" && params[0] == ty[K::Int]) ||
         (name == "cvtsi64_si128" && params[0] == ty[K::LLong]))) {
      clear();
      b.emit(ir::Store, ir::Void, {dst, src});
      return dst;
    }
  }

  struct Lane {
    string_view set, broadcast, equal;
    K scalar;
    ir::Type bits;
  };
  static constexpr Lane lanes[] = {
      {"set1_epi8", "broadcastb_epi8", "cmpeq_epi8", K::Char, ir::U8},
      {"set1_epi16", "broadcastw_epi16", "cmpeq_epi16", K::Short, ir::U16},
      {"set1_epi32", "broadcastd_epi32", "cmpeq_epi32", K::Int, ir::U32},
      {"set1_epi64x", "broadcastq_epi64", "cmpeq_epi64", K::LLong, ir::U64}};
  for (const auto &lane : lanes) {
    auto t = lane.bits;
    if (params.size() == 1 &&
        ((name == lane.set && params[0] == ty[lane.scalar]) ||
         (name == lane.broadcast && integer_vector(params[0], 16)))) {
      int value = name == lane.set ? args[1] : b.emit(ir::Load, t, {args[1]});
      for (int i = 0; i < width; i += ir::size(t))
        b.emit(ir::Store, ir::Void, {offset(dst, i), value});
      return dst;
    }
    if (name == lane.equal && params.size() == 2 && params[0] == result &&
        params[1] == result) {
      for (int i = 0; i < width; i += ir::size(t)) {
        int a = b.emit(ir::Load, t, {offset(args[1], i)});
        int c = b.emit(ir::Load, t, {offset(args[2], i)});
        int equal = b.emit(ir::Eq, ir::Bool, {a, c});
        int mask = b.emit(ir::Neg, t, {cast(equal, ir::Bool, t)});
        b.emit(ir::Store, ir::Void, {offset(dst, i), mask});
      }
      return dst;
    }
  }
  return std::nullopt;
}
} // namespace cf::front
