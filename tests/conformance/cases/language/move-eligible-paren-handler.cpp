/* cf-test
purpose = "Classify a catch parameter returned by name."
clauses = ["expr.prim.id.unqual", "dcl.type.auto.deduct", "dcl.type.decltype"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>

decltype(auto) f(int) {
  try {
    throw 42;
  } catch (int i) {
    return (i);
  }
}
static_assert(std::is_same_v<decltype(f(42)), int &&>);
int main() { return 42; }
