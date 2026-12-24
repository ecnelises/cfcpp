/* cf-test
purpose = "Use real and complex overloads from the type-generic math header."
clauses = ["depr.tgmath.h.syn"]
mode = "run"
result = 42
years = [20]
hosted = true
*/
#include <tgmath.h>

int main() {
  auto z = std::complex<float>(3, 4);
  return std::abs(z) == 5 && std::sqrt(1764) == 42 ? 42 : 1;
}
