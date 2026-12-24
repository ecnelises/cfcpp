/* cf-test
purpose = "Drop top-level const for an enumeration prvalue."
clauses = ["expr.call", "expr.type"]
mode = "run"
result = 42
*/
#include <type_traits>
enum E { n = 42 };
const E f() { return n; }
static_assert(std::is_same_v<decltype(f()), E>);
int main() { return f(); }
