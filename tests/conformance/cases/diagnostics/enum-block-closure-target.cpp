/* cf-test
purpose = "The outer function cannot jump into a lambda."
clauses = ["stmt.label", "expr.prim.lambda"]
mode = "diagnose"
code = "E.jump"
*/
int main() {
  goto done; // cf-fail
  return []() {
    done:
      return 1;
  }();
}
