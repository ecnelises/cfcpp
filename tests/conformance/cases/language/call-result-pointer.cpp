/* cf-test
purpose = "Remove the top-level qualifier and retain the pointee type."
clauses = ["expr.call", "expr.type"]
mode = "run"
result = 42
*/
#include <type_traits>
const int n = 42;
const int *const f() { return &n; }
static_assert(std::is_same_v<decltype(f()), const int *>);
int main() { return *f(); }
