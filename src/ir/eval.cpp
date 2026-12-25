#include "ir/ir.hpp"
#include <bit>
#include <cmath>
#include <limits>

namespace cf::ir {
namespace {
template <class F> uint64_t bits(F x) {
  if constexpr (sizeof(F) == 8)
    return std::bit_cast<uint64_t>(x);
  else
    return std::bit_cast<uint32_t>(x);
}
template <class F> F number(Type t, uint64_t v) {
  if (t == F64)
    return F(std::bit_cast<double>(v));
  if (t == F32)
    return F(std::bit_cast<float>(uint32_t(v)));
  if (sign(t))
    return F(int64_t(v));
  return F(v);
}
template <class F> std::optional<uint64_t> real(Op op, F x, F y, bool strict) {
  F result = 0;
  switch (op) {
  case Add:
    result = x + y;
    break;
  case Sub:
    result = x - y;
    break;
  case Mul:
    result = x * y;
    break;
  case Div:
    if (strict && y == 0)
      return {};
    result = x / y;
    break;
  case Sqrt:
    if (strict && x < 0)
      return {};
    return bits(std::sqrt(x));
  case Neg:
    // Negation only changes the sign bit, even for infinities and NaNs.
    return bits(-x);
  case Eq:
    return x == y;
  case Ne:
    return x != y;
  case Lt:
    return x < y;
  case Le:
    return x <= y;
  case Gt:
    return x > y;
  case Ge:
    return x >= y;
  default:
    return {};
  }
  if (strict && !std::isfinite(result))
    return {};
  return bits(result);
}
} // namespace

std::optional<uint64_t> evaluate(Op op, Type from, Type to, uint64_t a,
                                 uint64_t b, bool strict) {
  a = normalize(a, from);
  b = op == Add && from == Ptr ? b : normalize(b, from);
  if (op == Cast) {
    if (from == to)
      return a;
    if (to == F32)
      return bits(number<float>(from, a));
    if (to == F64)
      return bits(number<double>(from, a));
    if (floating(from)) {
      auto x = number<double>(from, a);
      if (to == Bool)
        return x != 0;
      auto limit = std::ldexp(1.0, size(to) * 8 - sign(to));
      x = std::trunc(x);
      if (!(x >= (sign(to) ? -limit : 0) && x < limit))
        return {};
      return normalize(sign(to) ? uint64_t(int64_t(x)) : uint64_t(x), to);
    }
    return normalize(a, to);
  }
  if (from == F32)
    return real(op, number<float>(from, a), number<float>(from, b), strict);
  if (from == F64)
    return real(op, number<double>(from, a), number<double>(from, b), strict);
  int64_t x = int64_t(a), y = int64_t(b);
  bool s = sign(from);
  int width = size(from) * 8;
  bool less = s ? x < y : a < b;
  uint64_t v = 0;
  // Check the bounds before the operation. The arithmetic below uses
  // unsigned bit patterns even when the guest type is signed.
  if (strict && s) {
    uint64_t limit = uint64_t(1) << (width - 1);
    int64_t lo = int64_t(0 - limit), hi = int64_t(limit - 1);
    if (op == Neg && x == lo)
      return {};
    if (op == Add && ((y > 0 && x > hi - y) || (y < 0 && x < lo - y)))
      return {};
    if (op == Sub && ((y > 0 && x < lo + y) || (y < 0 && x > hi + y)))
      return {};
    if (op == Mul) {
      // The magnitude of the most negative value fits only in unsigned.
      uint64_t left = x < 0 ? 0 - a : a, right = y < 0 ? 0 - b : b;
      uint64_t bound = (x < 0) == (y < 0) ? limit - 1 : limit;
      if (left && right > bound / left)
        return {};
    }
  }
  switch (op) {
  case Clz:
    return std::countl_zero(a) - (64 - width);
  case Ctz:
    return a ? std::countr_zero(a) : width;
  case Popcount:
    return std::popcount(a);
  case Neg:
    v = 0 - a;
    break;
  case Not:
    v = ~a;
    break;
  case Add:
    v = a + b;
    break;
  case Sub:
    v = a - b;
    break;
  case Mul:
    v = a * b;
    break;
  case Div:
  case Mod:
    if (!b ||
        (s && y == -1 && a == normalize(uint64_t(1) << (width - 1), from)))
      return {};
    if (op == Div)
      v = s ? uint64_t(x / y) : a / b;
    else
      v = s ? uint64_t(x % y) : a % b;
    break;
  case BitAnd:
    v = a & b;
    break;
  case BitOr:
    v = a | b;
    break;
  case BitXor:
    v = a ^ b;
    break;
  case Shl:
  case Shr:
    if (b >= unsigned(width))
      return {};
    v = op == Shl ? a << b : s ? uint64_t(x >> b) : a >> b;
    break;
  case Eq:
    return a == b;
  case Ne:
    return a != b;
  case Lt:
    return less;
  case Le:
    return less || a == b;
  case Gt:
    return !less && a != b;
  case Ge:
    return !less;
  default:
    return {};
  }
  return normalize(v, to);
}
} // namespace cf::ir
