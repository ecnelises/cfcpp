/* cf-test
purpose = "Reduce cube roots to a bounded interval for normal and subnormal magnitudes."
clauses = ["cmath.syn", "c.math"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <limits>
#include <math.h>
int main() {
  if (!std::signbit(cbrtf(-0.f)) || cbrtl(-HUGE_VALL) != -HUGE_VALL ||
      !std::isnan(std::cbrt(NAN)))
    return 1;
  if (std::cbrt(-0x1p-1074) != -0x1p-358 || std::cbrt(0x1p1023) != 0x1p341)
    return 2;
  double x = std::cbrt(std::numeric_limits<double>::max());
  if (x <= 0x1.4p341 || x >= 0x1.5p341)
    return 3;
  return std::abs(std::cbrt(-27) + 3) < 1e-15 ? 42 : 4;
}
