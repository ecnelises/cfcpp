/* cf-test
purpose = "Extend incomplete elliptic integrals through whole periods and across half pi."
clauses = ["sf.cmath.ellint.1", "sf.cmath.ellint.2", "sf.cmath.ellint.3"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <numbers>
#include <type_traits>
static_assert(std::is_same_v<decltype(std::ellint_3(.5f, 0, .25f)), double>);
int main() {
  double k = 0.9999999999998863;
  if (std::abs(std::ellint_1(k, 1.5707963291795528) - 15.947386118530284) > 1e-14)
    return 1;
  if (std::abs(std::ellint_2(1., -std::numbers::pi) + 2) > 1e-15)
    return 2;
  double a = std::ellint_3(.5, -5., 1.1);
  double b = std::ellint_3(.5, -5., std::numbers::pi - 1.1);
  if (std::abs(a + b - 2 * std::comp_ellint_3(.5, -5.)) > 1e-14)
    return 3;
  return std::signbit(std::ellint_1f(.25f, -0.f)) ? 42 : 4;
}
