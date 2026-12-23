/* cf-test
purpose = "Use the signs of zeros and infinities when choosing inverse quadrants."
clauses = ["cmath.syn", "c.math"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <numbers>
#include <type_traits>
#include <math.h>
static_assert(std::is_same_v<decltype(std::atan2(0.f, 1)), double>);
static_assert(std::is_same_v<decltype(std::atan2(0.f, 1.f)), float>);
int main() {
  double pi = std::numbers::pi;
  if (!std::signbit(atan2(-0., 1.)) || std::atan2(-0., -0.) != -pi ||
      std::atan2(0., -1.) != pi || std::atan2(1., -0.) != pi / 2)
    return 1;
  if (std::atan2(HUGE_VAL, HUGE_VAL) != pi / 4 ||
      std::atan2(-HUGE_VAL, -HUGE_VAL) != -3 * pi / 4 ||
      std::atan(-HUGE_VAL) != -pi / 2)
    return 2;
  if (!std::signbit(std::asin(-0.)) || !std::signbit(sinf(-0.f)) ||
      !std::signbit(tanl(-0.L)) || cosf(-0.f) != 1.f)
    return 3;
  if (std::acos(-1.) != pi || std::asin(1.) != pi / 2 || std::acos(1.) != 0)
    return 4;
  if (!std::isnan(std::asin(2.)) || !std::isnan(std::acos(-2.)) ||
      !std::isnan(std::sin(HUGE_VAL)) || !std::isnan(std::tan(NAN)))
    return 5;
  return std::abs(std::asin(std::sin(-0.8)) + 0.8) < 1e-15 ? 42 : 6;
}
