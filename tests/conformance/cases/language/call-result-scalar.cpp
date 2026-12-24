/* cf-test
purpose = "Strip top-level const from a scalar function call."
clauses = ["expr.call", "expr.type"]
mode = "run"
result = 42
*/
#include <type_traits>
const int f() { return 42; }
static_assert(std::is_same_v<decltype(f()), int>);
int main() { return f(); }
