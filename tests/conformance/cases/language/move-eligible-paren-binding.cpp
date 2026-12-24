/* cf-test
purpose = "A structured binding is not itself a variable eligible for implicit move."
clauses = ["expr.prim.id.unqual", "dcl.type.auto.deduct", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>

decltype(auto) f(int) {
  int a[]{42};
  auto [i] = a;
  return (i);
}
static_assert(std::is_same_v<decltype(f(42)), int &>);
int main() { return 42; }
