/* cf-test
purpose = "Suppress the conversion for a generic explicit object lambda"
clauses = ["dcl.fct","expr.prim.lambda.closure","meta.rel"]
mode = "run"
result = 42
years = [23,26]
hosted = true
*/
#include <type_traits>
int main() {
  auto f = [](this auto self, int x) { return x; };
  static_assert(!std::is_convertible_v<decltype(f), int (*)(int, int)>);
  return f(42);
}
