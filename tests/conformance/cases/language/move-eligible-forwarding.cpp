/* cf-test
purpose = "Deduce a forwarding reference from an eligible parameter."
clauses = ["expr.prim.id.unqual", "dcl.type.auto.deduct", "dcl.type.decltype"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>

auto &&f(int &&i) { return i; }
static_assert(std::is_same_v<decltype(f(42)), int &&>);
int main() { return 42; }
