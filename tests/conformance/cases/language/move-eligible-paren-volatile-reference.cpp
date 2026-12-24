/* cf-test
purpose = "Keep references to volatile objects as lvalues."
clauses = ["expr.prim.id.unqual", "dcl.type.auto.deduct", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>

decltype(auto) f(volatile int &&i) { return (i); }
static_assert(std::is_same_v<decltype(f(42)), volatile int &>);
int main() { return 42; }
