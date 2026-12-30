/* cf-test
purpose = "Reject redeclaration of the initializer in the outermost else block."
clauses = ["stmt.if", "basic.scope.block"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int main() {
  if constexpr (int n = 42; true)
    return n;
  else {
    int n = 0; // cf-fail
  }
  return 0;
}
