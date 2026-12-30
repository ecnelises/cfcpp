/* cf-test
purpose = "Require a constant initializer for a discarded constexpr declaration."
clauses = ["stmt.if", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
int g();
int main() {
  if constexpr (false) {
    constexpr int i = g(); // cf-fail
  }
  return 42;
}
