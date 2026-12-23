/* cf-test
purpose = "Test exponent range reduction, subnormals and cancellation at zero."
clauses = ["cmath.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
int main() {
  if (std::exp2(-1074) != 0x1p-1074 || std::exp2f(-149.f) != 0x1p-149f)
    return 1;
  if (std::expm1(0x1p-60) != 0x1p-60 || !std::signbit(std::expm1(-0.0)))
    return 2;
  if (!std::isinf(std::exp(800)) || std::exp(-HUGE_VAL) != 0)
    return 3;
  if (std::abs(std::exp(1.0) - 2.718281828459045) > 1e-15)
    return 4;
  return std::abs(std::expm1(0.25) - 0.2840254166877415) < 1e-15 ? 42 : 5;
}
