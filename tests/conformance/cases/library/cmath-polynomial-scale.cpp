/* cf-test
purpose = "Rescale a late recurrence term, a tiny odd argument and the spherical diagonal."
clauses = ["sf.cmath.hermite", "sf.cmath.assoc.legendre", "sf.cmath.sph.legendre"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <numbers>
int main() {
  if (std::hermite(2, 0x1p500) != 0x1p1002 ||
      std::assoc_legendre(2, 1, 0x1p-1074) != 0x3p-1074)
    return 1;
  double polar = std::sph_legendre(127, 127, std::numbers::pi / 2);
  if (!(polar < -1 && polar > -1.1))
    return 2;
  double near = std::sph_legendre(2, 1, 0x1p-100);
  return near < -0x1p-101 && near > -0x1p-100 ? 42 : 3;
}
