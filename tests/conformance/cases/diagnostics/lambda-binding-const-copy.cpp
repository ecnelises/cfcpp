/* cf-test
purpose = "Reject modification after querying the declared type of a non-mutable capture."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.type.modify"
*/
#include <type_traits>
int main() {
  int n = 42;
  auto l = [=]() {
    using N = decltype(n);
    n = 42; // cf-fail
    return n;
  };
  return l();
}
