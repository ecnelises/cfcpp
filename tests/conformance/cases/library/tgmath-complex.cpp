/* cf-test
purpose = "Use real and complex overloads from the type-generic math header."
clauses = ["tgmath.h.syn"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <tgmath.h>

int main() {
  auto z = std::complex<double>(1, 2);
  auto pair = z * std::conj(z);
  return std::norm(z) == 5 && pair.real() == 5 && std::hypot(3, 4) == 5 ? 42
                                                                        : 1;
}
