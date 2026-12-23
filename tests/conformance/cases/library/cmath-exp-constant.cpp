/* cf-test
purpose = "Evaluate elementary functions in C++26 constant expressions."
clauses = ["cmath.syn", "expr.const"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <cmath>
static_assert(std::exp2(10.) == 1024);
static_assert(std::log2(0x1p-90f) == -90);
static_assert(std::expm1(0.) == 0);
static_assert(std::log1p(0.) == 0);
static_assert(std::log(1.) == 0);
static_assert(std::exp(0.) == 1);
int main() { return 42; }
