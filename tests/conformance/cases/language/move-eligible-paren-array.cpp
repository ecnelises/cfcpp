/* cf-test
purpose = "Preserve array extent in an eligible local array return."
clauses = ["expr.prim.id.unqual", "dcl.type.auto.deduct", "dcl.type.decltype"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>

decltype(auto) f(int) {
  int i[3];
  return (i);
}
static_assert(std::is_same_v<decltype(f(42)), int (&&)[3]>);
int main() { return 42; }
