/* cf-test
purpose = "Strip top-level const through a function pointer."
clauses = ["expr.call", "expr.type"]
mode = "run"
result = 42
*/
#include <type_traits>
const int f() { return 42; }
auto p = &f;
static_assert(std::is_same_v<decltype(p()), int>);
int main() { return p(); }
