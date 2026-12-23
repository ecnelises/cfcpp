/* cf-test
purpose = "Keep the late terms of a series whose order is close to a negative integer."
clauses = ["sf.cmath.cyl.bessel.j", "sf.cmath.cyl.bessel.i", "sf.cmath.cyl.neumann"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
int main() {
  double j = std::cyl_bessel_j(-48.99999999999999, 22.006134228628007);
  double i = std::cyl_bessel_i(-13.999999999999998, 1.1156920399376626);
  if (std::abs(j - .0010927438154069483) > 1e-17 ||
      std::abs(i + .038214135836734144) > 1e-16)
    return 1;
  return std::abs(std::cyl_neumann(-.25, .5) + .010738813388174347) < 1e-17 ? 42 : 2;
}
