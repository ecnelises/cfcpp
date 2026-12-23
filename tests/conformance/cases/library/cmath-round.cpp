/* cf-test
purpose = "Round halfway cases and preserve signs of zero fractional parts."
clauses = ["cmath.syn", "c.math.abs"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
int main() {
  if (std::round(-2.5) != -3 || std::lround(2.5f) != 3)
    return 1;
  if (std::floor(-0.1) != -1 || !std::signbit(std::ceil(-0.1)))
    return 2;
  if (std::trunc(0x1.fffffffffffffp+1023) != 0x1.fffffffffffffp+1023)
    return 3;
  double whole = 0;
  double fraction = std::modf(-12.0, &whole);
  if (whole != -12 || !std::signbit(fraction))
    return 4;
  return std::abs(-42.0f) == 42 && !std::signbit(std::fabs(-0.0)) ? 42 : 5;
}
