/* cf-test
purpose = "Classify a call returning an rvalue reference to a function as an lvalue."
clauses = ["expr.call", "expr.type"]
mode = "run"
result = 42
*/
#include <type_traits>
using F = int();
int run() { return 42; }
F &&f() { return run; }
static_assert(std::is_same_v<decltype(f()), F &>);
int main() { return f()(); }
