/* cf-test
purpose = "Use a floating conversion in a constant call to the cmath overload."
clauses = ["c.math.abs", "expr.const"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <cmath>
struct Input {
  constexpr operator float() const { return -42.0f; }
};
constexpr int check() { return std::abs(Input{}) == 42.0f ? 42 : 0; }
static_assert(check() == 42);
int main() { return check(); }
