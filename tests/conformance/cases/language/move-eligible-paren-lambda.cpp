/* cf-test
purpose = "Deduce a reference from a parameter inside a lambda."
clauses = ["expr.prim.id.unqual", "dcl.type.auto.deduct", "dcl.type.decltype"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>

decltype(auto) f(int n) {
  return [](int i) -> decltype(auto) { return (i); }(n);
}
static_assert(std::is_same_v<decltype(f(42)), int &&>);
int main() { return 42; }
