/* cf-test
purpose = "Preserve const for an unparenthesized name."
clauses = ["expr.prim.id.unqual", "dcl.type.auto.deduct", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>

decltype(auto) f(int n) {
  const int i = n;
  return i;
}
static_assert(std::is_same_v<decltype(f), const int(int)>);
static_assert(std::is_same_v<decltype(f(42)), int>);
int main() { return 42; }
