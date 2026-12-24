/* cf-test
purpose = "Round exact products and residuals with the caller direction and retain the sign of a zero result."
clauses = ["cfenv.syn", "cmath.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cfenv>
#include <cmath>
#include <limits>
int main() {
  double high = std::numeric_limits<double>::max();
  std::fesetround(FE_DOWNWARD);
  if (std::fma(1., 1., 0x1p-53) != 1.0)
    return 1;
  if (!std::signbit(std::fma(2., 3., -6.)) ||
      !std::signbit(std::fma(-0., 2., 0.)))
    return 2;
  if (std::fma(high, 2., high) != high || std::scalbn(high, 1) != high)
    return 3;
  if (std::fma(-0x1p-1022, 0x1p-53, 0.) != -0x1p-1074)
    return 4;
  std::fesetround(FE_UPWARD);
  if (std::fma(1., 1., 0x1p-53) != 0x1.0000000000001p0)
    return 5;
  if (std::signbit(std::fma(-2., 3., 6.)) ||
      !std::signbit(std::fma(-0., 2., -0.)))
    return 6;
  if (std::fma(-high, 2., -high) != -high || std::scalbn(-high, 1) != -high)
    return 7;
  return std::ldexp(1., -1200) == 0x1p-1074 && std::scalbn(-1., -1200) == 0.
             ? 42
             : 8;
}
