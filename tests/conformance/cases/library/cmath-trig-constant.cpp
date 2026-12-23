/* cf-test
purpose = "Evaluate circular functions and their inverses in C++26 constant expressions."
clauses = ["cmath.syn", "expr.const"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <cmath>
#include <numbers>
static_assert(std::sin(1.e300) < -0.81 && std::cos(1.e300) < -0.57);
static_assert(std::tan(0.25) > 0.25);
static_assert(std::atan(1.f) == std::numbers::pi_v<float> / 4);
static_assert(std::atan2(1., -1.) == 3 * std::numbers::pi / 4);
static_assert(std::acos(1.) == 0);
static_assert(std::asin(-1.) == -std::numbers::pi / 2);
int main() { return 42; }
