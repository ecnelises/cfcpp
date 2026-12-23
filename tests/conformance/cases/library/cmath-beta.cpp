/* cf-test
purpose = "Combine beta values at integral, half-integral and widely separated arguments."
clauses = ["sf.cmath.beta", "cmath.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <math.h>
#include <numbers>
#include <type_traits>
static_assert(std::is_same_v<decltype(std::beta(1, 1.f)), double>);
static_assert(std::is_same_v<decltype(std::beta(1., 2.L)), long double>);
int main() {
  if (betaf(1, 4) != .25f || std::betal(3, 2) != 1.L / 12)
    return 1;
  if (std::abs(std::beta(.5, .5) - std::numbers::pi) > 1e-15)
    return 2;
  double value = beta(.5, 0x1p1000);
  double expected = std::sqrt(std::numbers::pi) * 0x1p-500;
  return std::abs(value / expected - 1) < 1e-14 ? 42 : 3;
}
