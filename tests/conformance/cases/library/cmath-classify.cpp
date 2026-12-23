/* cf-test
purpose = "Classify bit patterns, signed zeros and unordered comparisons."
clauses = ["c.math.fpclass", "cmath.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
int main() {
  if (std::fpclassify(-0.0) != FP_ZERO || !std::signbit(-0.0f))
    return 1;
  if (std::fpclassify(0x1p-149f) != FP_SUBNORMAL || !std::isnormal(0x1p-1022))
    return 2;
  if (std::isfinite(NAN) || !std::isinf(-HUGE_VAL) || !std::isnan(NAN))
    return 3;
  if (!std::isunordered(1, NAN) || std::islessgreater(NAN, 1))
    return 4;
  if (std::isgreater(1u, -2) && std::islessequal(1, 1.f) && std::isnormal(42))
    return 42;
  return 5;
}
