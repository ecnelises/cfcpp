/* cf-test
purpose = "Evaluate square roots and scaled norms at translation time."
clauses = ["cmath.syn", "c.math.hypot3", "expr.const"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <cmath>
static_assert(std::sqrt(1764) == 42);
static_assert(std::sqrtf(2.f) == 0x1.6a09e6p+0f);
static_assert(std::sqrtl(81.L) == 9.L);
static_assert(std::signbit(std::sqrt(-0.0)));
static_assert(std::hypot(3.0, 4.0) == 5.0);
static_assert(std::hypot(2, 3, 6) == 7.0);
int main() { return 42; }
