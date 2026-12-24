/* cf-test
purpose = "Preserve function lvalues through a pointer call."
clauses = ["expr.call", "expr.type"]
mode = "run"
result = 42
*/
#include <type_traits>
using F = int();
int run() { return 42; }
F &&f() { return run; }
auto p = &f;
static_assert(std::is_same_v<decltype(p()), F &>);
int main() { return p()(); }
