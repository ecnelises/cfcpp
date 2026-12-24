/* cf-test
purpose = "Deduce a return value inside a function pointer declarator."
clauses = ["dcl.type.auto.deduct", "dcl.ptr"]
mode = "run"
result = 42
*/
#include <type_traits>
long twice(int v) { return 2 * v; }
int main() {
  auto (*op)(int) = twice;
  static_assert(std::is_same_v<decltype(op), long (*)(int)>);
  return op(21);
}
