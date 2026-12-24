/* cf-test
purpose = "Select the correct floating-point result for mixed mathematical arguments and preserve subnormals."
clauses = ["stdfloat.syn", "cmath.syn", "numbers", "c.math"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <cmath>
#include <numbers>
#include <stdfloat>
#include <type_traits>
using F = std::float32_t;
using D = std::float64_t;
static_assert(std::is_same_v<decltype(std::fabs(F())), F>);
static_assert(std::is_same_v<decltype(std::sqrt(D())), D>);
static_assert(std::is_same_v<decltype(std::fma(F(), D(), 0.)), D>);
static_assert(std::is_same_v<decltype(std::hypot(F(), F())), F>);
static_assert(std::is_same_v<decltype(std::pow(F(), 1)), double>);
static_assert(std::numbers::pi_v<F> == 0x1.921fb6p1F32);
static_assert(std::numbers::pi_v<D> == 0x1.921fb54442d18p1F64);
static_assert(std::nextafter(F(0), F(1)) == 0x1p-149F32);
static_assert(std::scalbn(1.F64, -1074) ==
              std::numeric_limits<D>::denorm_min());
int main() {
  F x = -3.5f32;
  if (!std::signbit(x) || std::abs(x) != 3.5f32 || std::sqrt(25.F32) != 5)
    return 1;
  if (std::sqrt(4.F64) != 2 || std::hypot(3.F32, 4.F32) != 5)
    return 2;
  if (std::exp2(1.0f32) != 2 || std::log2(8.0f64) != 3)
    return 3;
  if (std::fma(0x1.000002p0f32, 0x1.fffffcp-1F32, -1.f32) != -0x1p-46f32)
    return 4;
  return 42;
}
