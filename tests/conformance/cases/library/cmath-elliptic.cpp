/* cf-test
purpose = "Check complete integrals at zero modulus and near the unit endpoint."
clauses = ["sf.cmath.comp.ellint.1", "sf.cmath.comp.ellint.2", "sf.cmath.comp.ellint.3"]
mode = "run"
result = 42
hosted = true
*/
#include <math.h>
#include <numbers>
#include <type_traits>
static_assert(std::is_same_v<decltype(comp_ellint_1(0)), double>);
static_assert(std::is_same_v<decltype(comp_ellint_3(0.f, .5L)), long double>);
int main() {
  if (std::comp_ellint_1(0) != std::numbers::pi / 2 ||
      comp_ellint_2f(-1) != 1)
    return 1;
  if (std::abs(comp_ellint_2(.999999999) - 1.000000010901353) > 2e-15)
    return 2;
  if (std::abs(std::comp_ellint_3l(0, .75L) - std::numbers::pi) > 1e-15)
    return 3;
  double large = std::comp_ellint_3(.5, -1e300);
  return std::abs(large * 1e150 - std::numbers::pi / 2) < 1e-14 ? 42 : 4;
}
