/* cf-test
purpose = "Apply a constexpr conversion and a long double absolute value."
clauses = ["c.math.abs", "expr.const"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <cstdlib>
struct Input {
  constexpr operator long double() const { return -42.0L; }
};
constexpr int check() { return std::abs(Input{}) == 42.0L ? 42 : 0; }
static_assert(check() == 42);
int main() { return check(); }
