/* cf-test
purpose = "Keep the complementary error function nonzero after erf has rounded to one."
clauses = ["cmath.syn", "c.math"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <math.h>
int main() {
  if (std::erf(10.) != 1 || std::erfc(10.) < 2.08e-45 || std::erfc(10.) > 2.1e-45)
    return 1;
  if (!(std::erfc(27.) > 0 && std::erfc(27.) < 1e-318) || std::erfc(28.) != 0)
    return 2;
  if (std::erfc(-HUGE_VAL) != 2 || erff(HUGE_VALF) != 1 ||
      !std::signbit(erfl(-0.L)) || !std::isnan(erfc(NAN)))
    return 3;
  if (std::abs(std::erf(1.5) - 0.9661051464753108) > 3e-16)
    return 4;
  return std::abs(std::erfc(4.260950597710178) - 1.6817725476116635e-9) < 6e-25 ? 42 : 5;
}
