/* cf-test
purpose = "Validate scaled modified Bessel values through complementary order products."
clauses = ["sf.cmath.cyl.bessel.i", "sf.cmath.cyl.bessel.k"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <numbers>
int main() {
  double x = 0.5;
  if (std::abs(std::cyl_bessel_k(.5, x) - std::sqrt(std::numbers::pi)*std::exp(-x)) > 1e-15)
    return 1;
  if (std::abs(std::cyl_bessel_i(0., x) - 1.0634833707413235) > 1e-15)
    return 2;
  x = 650.;
  double w = std::cyl_bessel_i(12.25, x)*std::cyl_bessel_k(13.25, x)
           + std::cyl_bessel_i(13.25, x)*std::cyl_bessel_k(12.25, x);
  return std::abs(w*x - 1) < 5e-15 ? 42 : 3;
}
