/* cf-test
purpose = "Observe nearest-even rounding in the initial floating-point environment."
clauses = ["cmath.syn", "c.math"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <math.h>
int main() {
  if (!std::signbit(nearbyintf(-0.5f)) || std::rint(2.5) != 2 ||
      rintl(-3.5L) != -4)
    return 1;
  if (std::lrint(-2.5) != -2 || std::lround(-2.5) != -3 ||
      std::llrint(1.5f) != 2 || llrintl(0.5L) != 0)
    return 2;
  if (!std::isinf(std::nearbyint(HUGE_VAL)) || !std::isnan(std::rint(NAN)))
    return 3;
  if (std::rint(0x1.fffffffffffffp51) != 0x1p52)
    return 4;
  return std::llround(-0x1p63) == (-9223372036854775807LL - 1) ? 42 : 5;
}
