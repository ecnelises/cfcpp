/* cf-test
purpose = "Locate the first pole of the third integral on adjacent binary64 endpoints."
clauses = ["sf.cmath.ellint.3", "sf.cmath.comp.ellint.1", "sf.cmath.comp.ellint.2"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <cerrno>
int main() {
  double a = std::ellint_3(0., 2., 0x1.921fb54442d18p-1);
  if (std::abs(a - 19.012501686914433) > 3e-14)
    return 1;
  errno = 0;
  if (!std::isnan(std::ellint_3(0., 2., 0x1.921fb54442d19p-1)) || errno != EDOM)
    return 2;
  errno = 0;
  if (!std::isnan(std::comp_ellint_2(1.25)) || errno != EDOM)
    return 3;
  return std::isinf(std::comp_ellint_1(1.)) ? 42 : 4;
}
