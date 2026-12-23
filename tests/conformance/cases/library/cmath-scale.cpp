/* cf-test
purpose = "Split and reassemble subnormals and round ties to even."
clauses = ["cmath.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
int main() {
  int exp = 0;
  double mantissa = std::frexp(-0x1p-1074, &exp);
  if (exp != -1073 || mantissa != -0.5 || std::ldexp(mantissa, exp) != -0x1p-1074)
    return 1;
  if (std::ldexp(3.0, -1075) != 0x1p-1073 || std::ldexp(5.0, -1075) != 0x1p-1073)
    return 2;
  if (std::scalbn(1.f, -149) != 0x1p-149f || std::ilogb(0x1p-149f) != -149)
    return 3;
  if (!std::isinf(std::scalbln(1., 2147483647L)))
    return 4;
  return std::logb(0.125) == -3 ? 42 : 5;
}
