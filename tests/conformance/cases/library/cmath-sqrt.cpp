/* cf-test
purpose = "Take both square-root widths through runtime function arguments."
clauses = ["cmath.syn", "c.math"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
float root(float x) { return std::sqrt(x); }
double root(double x) { return std::sqrt(x); }
int main() {
  if (root(1764.f) != 42.f || root(1764.) != 42.)
    return 1;
  if (!std::signbit(root(-0.0)) || !std::signbit(root(-0.0f)))
    return 2;
  if (!std::isnan(root(-1.0)) || !std::isinf(root(HUGE_VALF)))
    return 3;
  if (root(0x1p-1074) != 0x1p-537 || root(0x1p-148f) != 0x1p-74f)
    return 4;
  return std::sqrt(2) == 0x1.6a09e667f3bcdp+0 ? 42 : 5;
}
