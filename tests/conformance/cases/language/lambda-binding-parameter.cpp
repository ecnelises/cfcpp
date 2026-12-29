/* cf-test
purpose = "Keep parameter types in the enclosing context for a copy default."
clauses = ["expr.prim.lambda.capture", "expr.prim.id.unqual"]
mode = "run"
result = 42
*/
#include <type_traits>
int main() {
  int n = 42;
  auto l = [=](decltype((n)) y) {
    ++y;
    return n;
  };
  int m = 20;
  return l(m) + m - 21;
}
