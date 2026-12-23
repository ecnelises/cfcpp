/* cf-test
purpose = "Reduce logarithms of subnormals and retain digits close to one."
clauses = ["cmath.syn", "c.math"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
int main() {
  if (std::log2(0x1p-1074) != -1074 || std::log2f(0x1p-149f) != -149)
    return 1;
  if (std::log1p(0x1p-60) != 0x1p-60 || !std::signbit(std::log1p(-0.0)))
    return 2;
  if (std::abs(std::log10(1000.) - 3) > 1e-14)
    return 3;
  if (!std::isnan(std::log(-1.0)) || !std::isinf(std::log1p(-1.0)))
    return 4;
  return std::abs(std::log(2) - 0.6931471805599453) < 1e-15 ? 42 : 5;
}
