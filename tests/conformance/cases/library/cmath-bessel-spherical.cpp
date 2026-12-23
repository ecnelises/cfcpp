/* cf-test
purpose = "Use sine and cosine at order zero and normalize downward recurrence at high order."
clauses = ["sf.cmath.sph.bessel", "sf.cmath.sph.neumann"]
mode = "run"
result = 42
hosted = true
*/
#include <math.h>
int main() {
  if (sph_besself(0, 0) != 1 || std::sph_bessel(1, 0) != 0)
    return 1;
  if (std::abs(sph_neumannl(0, 1) + std::cos(1.)) > 1e-15 ||
      std::abs(sph_bessel(0, 3) - std::sin(3.)/3) > 1e-15)
    return 2;
  double x = 40;
  double v = std::sph_bessel(78, x);
  double w = std::sph_bessel(79, x);
  double y = std::sph_neumann(78, x);
  double z = std::sph_neumann(79, x);
  return std::abs((w*y - v*z)*x*x - 1) < 1e-14 ? 42 : 3;
}
