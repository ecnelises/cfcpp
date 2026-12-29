/* cf-test
purpose = "Avoid capturing a name shadowed in the body."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
#include <type_traits>
int main() {
  int n = 42;
  auto l = [=]() {
    int n = 42;
    return n;
  };
  static_assert(std::is_empty_v<decltype(l)>);
  return l();
}
