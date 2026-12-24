/* cf-test
purpose = "Preserve lvalue references to caller-owned objects."
clauses = ["expr.prim.id.unqual", "dcl.type.auto.deduct", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>
int n;
decltype(auto) f(int &i) { return (i); }
static_assert(std::is_same_v<decltype(f(n)), int &>);
int main() { return 42; }
