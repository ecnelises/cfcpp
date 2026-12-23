/* cf-test
purpose = "Evaluate both gamma and error function families during constant evaluation."
clauses = ["cmath.syn", "expr.const"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <cmath>
static_assert(std::tgamma(5.5) > 52.);
static_assert(std::lgamma(0.5) > 0.57);
static_assert(std::erf(1.) > 0.84);
static_assert(std::erfc(2.) < 0.005);
int main() { return 42; }
