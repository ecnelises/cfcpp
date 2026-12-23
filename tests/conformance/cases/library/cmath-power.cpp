/* cf-test
purpose = "Respect odd powers of signed zeros and reduce exponents close to one."
clauses = ["cmath.syn", "c.math"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <limits>
#include <numbers>
#include <type_traits>
static_assert(std::is_same_v<decltype(std::pow(2.f, 3)), double>);
static_assert(std::is_same_v<decltype(std::pow(2.f, 3.f)), float>);
int main() {
  if (!std::signbit(std::pow(-0., 3)) || std::signbit(std::pow(-0., 4)) ||
      std::pow(-0., -3) != -HUGE_VAL || std::pow(-HUGE_VAL, 0.5) != HUGE_VAL)
    return 1;
  if (std::pow(1., NAN) != 1 || std::pow(NAN, 0.) != 1 ||
      std::pow(-1., HUGE_VAL) != 1 || !std::isnan(std::pow(-2., 0.25)))
    return 2;
  double near = std::pow(0x1.0000000000001p0, 0x1p52);
  if (std::abs(near - std::numbers::e) > 1e-15)
    return 3;
  if (std::pow(2., -1074) != std::numeric_limits<double>::denorm_min())
    return 4;
  if (std::pow(-1., 0x1.fffffffffffffp52) != -1 ||
      std::pow(-1., 0x1p53) != 1)
    return 5;
  return std::pow(-1.5, 3) == -3.375 && std::pow(4, -0.5) == 0.5 ? 42 : 6;
}
