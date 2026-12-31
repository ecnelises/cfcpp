/* cf-test
purpose = "Evaluate the cstdlib double overload at compile time."
clauses = ["c.math.abs", "expr.const"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <cstdlib>
constexpr int check() {
  double v = -42.0;
  return std::abs(v) == 42.0 ? 42 : 0;
}
static_assert(check() == 42);
int main() { return check(); }
