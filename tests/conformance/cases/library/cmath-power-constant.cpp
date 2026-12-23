/* cf-test
purpose = "Use power and hyperbolic functions in C++26 constant evaluation."
clauses = ["cmath.syn", "expr.const"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <cmath>
static_assert(std::cbrt(-27.) == -3.);
static_assert(std::pow(3., 5.) == 243);
static_assert(std::pow(-2., 5.) == -32);
static_assert(std::sinh(0.125) > 0.125);
static_assert(std::coshf(0) == 1.f);
static_assert(std::tanh(100.) == 1);
static_assert(std::asinh(-0.25) < 0.);
static_assert(std::acosh(1.) == 0.);
static_assert(std::atanhl(0.125L) > 0.125L);
int main() { return 42; }
