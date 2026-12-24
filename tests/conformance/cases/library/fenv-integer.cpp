/* cf-test
purpose = "Use the current direction for integral rounding while nearbyint leaves the inexact flag alone."
clauses = ["cfenv.syn", "cmath.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cfenv>
#include <cfloat>
#include <cmath>
int main() {
  std::fesetround(FE_DOWNWARD);
  std::feclearexcept(FE_ALL_EXCEPT);
  if (std::nearbyint(-2.1) != -3 || std::nearbyintf(2.9f) != 2 ||
      std::fetestexcept(FE_INEXACT))
    return 1;
  if (std::rint(-2.1) != -3 || std::fetestexcept(FE_INEXACT) != FE_INEXACT)
    return 2;
  std::fesetround(FE_UPWARD);
  if (std::lrint(2.1) != 3 || std::llrintf(-2.9f) != -2 ||
      !std::signbit(std::nearbyint(-0.5)))
    return 3;
  std::fesetround(FE_TOWARDZERO);
  if (std::rint(1.7) != 1 || std::rint(-1.7) != -1 || FLT_ROUNDS != 0)
    return 4;
  std::fesetround(FE_TONEAREST);
  if (std::rint(2.5) != 2 || std::rint(3.5) != 4 || std::round(2.5) != 3)
    return 5;
  return 42;
}
