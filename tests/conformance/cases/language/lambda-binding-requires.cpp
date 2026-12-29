/* cf-test
purpose = "Keep uses in simple requirements unevaluated."
clauses = ["expr.prim.lambda.capture", "expr.prim.req"]
mode = "run"
result = 42
*/
#include <type_traits>
int main() {
  int n = 42;
  auto l = [=]() { return requires { n + 1; } ? 42 : 1; };
  static_assert(std::is_empty_v<decltype(l)>);
  return l();
}
