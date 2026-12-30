/* cf-test
purpose = "Check the argument of a discarded immediate invocation."
clauses = ["stmt.if", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
consteval int g(int i) { return i; }
int main(int n, char **) {
  if constexpr (false) {
    auto i = g(n); // cf-fail
  }
  return 42;
}
