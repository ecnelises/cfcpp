/* cf-test
purpose = "A subscript expression does not select a move-eligible variable."
clauses = ["expr.prim.id.unqual", "dcl.type.auto.deduct", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>

decltype(auto) f(int) {
  int a[]{1};
  return (a[0]);
}
static_assert(std::is_same_v<decltype(f(42)), int &>);
int main() { return 42; }
