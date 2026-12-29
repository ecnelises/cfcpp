/* cf-test
purpose = "Permit sizeof on an outer variable without a capture default."
clauses = ["expr.prim.lambda.capture", "expr.sizeof"]
mode = "run"
result = 42
*/
#include <type_traits>
int main() {
  int n = 42;
  auto l = [] { return int(sizeof(n)) == sizeof(int) ? 42 : 0; };
  return l();
}
