/* cf-test
purpose = "Use conversion rank before subrank in both operand orders and in conditional expressions."
clauses = ["expr.arith.conv", "conv.rank", "expr.cond", "meta.trans.other"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <stdfloat>
#include <type_traits>
using F = std::float32_t;
using D = std::float64_t;
template <class A, class B, class R> constexpr bool test() {
  return std::is_same_v<decltype(A() + B()), R> &&
         std::is_same_v<decltype(B() - A()), R> &&
         std::is_same_v<decltype(false ? A() : B()), R> &&
         std::is_same_v<std::common_type_t<B, A>, R>;
}
static_assert(test<F, float, F>() && test<F, double, double>());
static_assert(test<D, double, D>() && test<D, float, D>());
static_assert(test<D, long double, long double>());
static_assert(test<F, int, F>() && test<F, D, D>());
int main() {
  F x = 40.5f32;
  D y = 1.5F64;
  return int(x + y);
}
