/* cf-test
purpose = "Suppress the function pointer conversion on a captureless explicit object lambda"
clauses = ["dcl.fct","expr.prim.lambda.closure","meta.rel"]
mode = "run"
result = 42
years = [23,26]
hosted = true
*/
#include <type_traits>
int main() {
  auto f = [](this int n) { return n; };
  static_assert(!std::is_convertible_v<decltype(f), int (*)(int)>);
  return (&decltype(f)::operator())(42);
}
