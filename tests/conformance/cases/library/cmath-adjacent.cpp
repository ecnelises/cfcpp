/* cf-test
purpose = "Step through zero and across a binade boundary."
clauses = ["cmath.syn", "expr.const"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <cmath>
static_assert(std::signbit(std::nextafter(0.0, -0.0)));
static_assert(std::nextafter(1.0, 0.0) == 0x1.fffffffffffffp-1);
static_assert(std::nextafter(-1.0, -2.0) == -0x1.0000000000001p0);
static_assert(std::copysign(5.0, -0.0) == -5);
static_assert(std::fmin(5., 4.) == 4 && std::fdim(4., 5.) == 0);
int main() {
  if (std::nextafter(0.f, -1.f) != -0x1p-149f)
    return 1;
  return std::fmax(42., NAN) == 42 ? 42 : 2;
}
