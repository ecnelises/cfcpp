/* cf-test
purpose = "Type check the callee in a discarded statement."
clauses = ["stmt.if", "expr.call"]
mode = "diagnose"
code = "E.sema"
*/
int main() {
  int v = 42;
  if constexpr (false) {
    int i = 0;
    i(); // cf-fail
  }
  return v;
}
