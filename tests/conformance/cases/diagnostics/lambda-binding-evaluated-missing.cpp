/* cf-test
purpose = "Keep the capture requirement after a valid unevaluated use."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lookup.name"
*/
#include <type_traits>
int main() {
  int n = 42;
  auto l = []() {
    using N = decltype(n);
    return n; // cf-fail
  };
  return l();
}
