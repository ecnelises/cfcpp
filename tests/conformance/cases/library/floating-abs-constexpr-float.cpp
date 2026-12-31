/* cf-test
purpose = "Evaluate the cstdlib float overload at compile time."
clauses = ["c.math.abs", "expr.const"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <cstdlib>
constexpr int check() {
  float v = -42.0f;
  return std::abs(v) == 42.0f ? 42 : 0;
}
static_assert(check() == 42);
int main() { return check(); }
