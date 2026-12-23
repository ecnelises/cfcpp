/* cf-test
purpose = "Scale a high-order recurrence before an overflow and preserve the result sign."
clauses = ["sf.cmath.cyl.bessel.k", "sf.cmath.sph.neumann", "sf.cmath.cyl.neumann", "sf.cmath.cyl.bessel.i"]
mode = "run"
result = 42
hosted = true
*/
#include <version>
#include <cmath>
#include <cerrno>
static_assert(__cpp_lib_math_special_functions == 201603L);
int main() {
  double x = 6.619867154021486e-38;
  double k = std::cyl_bessel_k(87.91994439876459, x);
  double y = std::sph_neumann(87, x);
  if (!std::isinf(k) || k < 0 || !std::isinf(y) || y > 0)
    return 1;
  if (std::cyl_bessel_i(0, 0) != 1 || !std::isinf(std::cyl_neumann(0, 0)))
    return 2;
  errno = 0;
  return std::isnan(std::cyl_bessel_k(1, -1)) && errno == EDOM ? 42 : 3;
}
