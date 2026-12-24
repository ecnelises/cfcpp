/* cf-test
purpose = "Reevaluate a halfway addition and preserve the sign of exact cancellation across environment changes."
clauses = ["cfenv.syn", "expr.add", "expr.mul"]
mode = "run"
result = 42
hosted = true
*/
#include <cfenv>
#include <cmath>
#pragma STDC FENV_ACCESS ON
int main() {
  double x = 1.0, y = 0x1p-53;
  if (std::fesetround(FE_UPWARD))
    return 1;
  double first = x + y;
  double plus = x - x;
  float narrowed = static_cast<float>(1.0 + 0x1p-24);
  if (std::fesetround(FE_DOWNWARD))
    return 2;
  double second = x + y;
  double minus = x - x;
  float lower = static_cast<float>(1.0 + 0x1p-24);
  if (first != 0x1.0000000000001p0 || second != 1.0)
    return 3;
  if (narrowed != 0x1.000002p0f || lower != 1.0f)
    return 4;
  if (std::signbit(plus) || !std::signbit(minus))
    return 5;
  if (std::fesetround(FE_TOWARDZERO) || -1.0 - 0x1p-53 != -1.0)
    return 6;
  return 42;
}
