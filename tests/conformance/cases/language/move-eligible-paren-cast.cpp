/* cf-test
purpose = "An explicit cast to an lvalue reference is not a named operand."
clauses = ["expr.prim.id.unqual", "dcl.type.auto.deduct", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>

decltype(auto) f(int i) { return static_cast<int &>(i); }
static_assert(std::is_same_v<decltype(f(42)), int &>);
int main() { return 42; }
