/* cf-test
purpose = "Do not implicitly move the result of a conditional expression."
clauses = ["expr.prim.id.unqual", "dcl.type.auto.deduct", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>

decltype(auto) f(int i) { return (i ? i : i); }
static_assert(std::is_same_v<decltype(f(42)), int &>);
int main() { return 42; }
