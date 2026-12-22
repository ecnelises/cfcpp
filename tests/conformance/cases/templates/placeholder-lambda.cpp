/* cf-test
purpose = "A generic lambda can constrain an invented parameter"
clauses = ["dcl.spec.auto","expr.prim.lambda"]
mode = "run"
result = 42
*/
#include <concepts>
int main() {
  auto add = [](std::integral auto x) { return x + 1; };
  return add(41);
}
