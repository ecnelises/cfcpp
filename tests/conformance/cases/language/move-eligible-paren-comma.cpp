/* cf-test
purpose = "Do not implicitly move the right operand of a comma expression."
clauses = ["expr.prim.id.unqual", "dcl.type.auto.deduct", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>

decltype(auto) f(int i) { return (0, i); }
static_assert(std::is_same_v<decltype(f(42)), int &>);
int main() { return 42; }
