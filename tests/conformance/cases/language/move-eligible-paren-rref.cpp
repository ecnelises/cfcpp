/* cf-test
purpose = "Deduce the xvalue category of an rvalue reference."
clauses = ["expr.prim.id.unqual", "dcl.type.auto.deduct", "dcl.type.decltype"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>

decltype(auto) f(int &&i) { return (i); }
static_assert(std::is_same_v<decltype(f(42)), int &&>);
int main() { return 42; }
