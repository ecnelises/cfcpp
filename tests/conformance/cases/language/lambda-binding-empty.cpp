/* cf-test
purpose = "Keep the closure empty when the only reference is in sizeof."
clauses = ["expr.prim.lambda.capture", "expr.sizeof"]
mode = "run"
result = 42
*/
#include <type_traits>
int main() {
  int n = 42;
  auto l = [=] { return sizeof(n); };
  static_assert(std::is_empty_v<decltype(l)>);
  return l() == sizeof(n) ? 42 : 1;
}
