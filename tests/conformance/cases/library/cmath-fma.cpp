/* cf-test
purpose = "Fuse the product and sum across cancellation, overflow and half-way underflow."
clauses = ["cmath.syn", "c.math"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <limits>
#include <type_traits>
#include <math.h>
static_assert(std::is_same_v<decltype(std::fma(1.f, 2, 3.f)), double>);
static_assert(std::is_same_v<decltype(std::fma(1.f, 2.f, 3.f)), float>);
static_assert(std::is_same_v<decltype(std::fma(1.L, 2., 3)), long double>);
int main() {
  double max = std::numeric_limits<double>::max();
  if (std::fma(max, 2., -max) != max || std::fma(-max, 2., max) != -max)
    return 1;
  if (fmaf(0x1.000002p0f, 0x1.fffffcp-1f, -1.f) != -0x1p-46f)
    return 2;
  double u = 0x1p-1074;
  if (std::fma(u, 0.5, u) != 2 * u || std::fma(u, 0.5, 2 * u) != 2 * u)
    return 3;
  if (!std::signbit(std::fma(-0., 1., -0.)) ||
      std::signbit(std::fma(-0., 1., 0.)) ||
      std::signbit(std::fma(-1., 1., 1.)))
    return 4;
  if (!std::isnan(std::fma(HUGE_VAL, 0., 1.)) ||
      !std::isnan(std::fma(HUGE_VAL, 1., -HUGE_VAL)))
    return 5;
  return std::fma(1., 2., -HUGE_VAL) == -HUGE_VAL ? 42 : 6;
}
