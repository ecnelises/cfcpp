/* cf-test
purpose = "Exclude a namespace variable from move eligibility."
clauses = ["expr.prim.id.unqual", "dcl.type.auto.deduct", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>
int i;
decltype(auto) f(int) { return (i); }
static_assert(std::is_same_v<decltype(f(42)), int &>);
int main() { return 42; }
