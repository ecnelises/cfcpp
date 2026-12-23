/* cf-test
purpose = "Check the sign convention, unit endpoints and spherical normalization."
clauses = ["sf.cmath.legendre", "sf.cmath.assoc.legendre", "sf.cmath.sph.legendre"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <numbers>
int main() {
  if (std::legendref(5, -1.f) != -1 || std::legendre(10, 1) != 1)
    return 1;
  if (std::assoc_legendre(3, 2, 0.5) != 5.625 ||
      std::assoc_legendrel(1, 1, 0) != 1 || std::assoc_legendre(2, 4, 1) != 0)
    return 2;
  double y = std::sph_legendre(1, 1, std::numbers::pi / 2);
  if (std::abs(y + std::sqrt(3 / (8 * std::numbers::pi))) > 1e-15)
    return 3;
  return std::sph_legendref(0, 0, 1) == float(.28209479177387814) ? 42 : 4;
}
