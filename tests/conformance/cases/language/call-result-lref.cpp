/* cf-test
purpose = "Retain cv-qualification of an lvalue reference result."
clauses = ["expr.call", "expr.type"]
mode = "run"
result = 42
*/
#include <type_traits>
const int n = 42;
const int &f() { return n; }
static_assert(std::is_same_v<decltype(f()), const int &>);
int main() { return f(); }
