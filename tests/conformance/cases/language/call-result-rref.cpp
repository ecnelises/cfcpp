/* cf-test
purpose = "Keep cv-qualification of a reference to an object."
clauses = ["expr.call", "expr.type"]
mode = "run"
result = 42
*/
#include <type_traits>
const int n = 42;
const int &&f() { return static_cast<const int &&>(n); }
static_assert(std::is_same_v<decltype(f()), const int &&>);
int main() { return f(); }
