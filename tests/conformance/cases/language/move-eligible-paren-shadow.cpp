/* cf-test
purpose = "Classify a new object in a nested block by its own declaration."
clauses = ["expr.prim.id.unqual", "dcl.type.auto.deduct", "dcl.type.decltype"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>
int i;
decltype(auto) f(int &v) {
  {
    int v = 42;
    return (v);
  }
}
static_assert(std::is_same_v<decltype(f(i)), int &&>);
int main() { return 42; }
