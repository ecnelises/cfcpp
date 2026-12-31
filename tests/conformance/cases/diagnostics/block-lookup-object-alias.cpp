/* cf-test
purpose = "Reject the name of an object reused by a type alias."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int main() {
  int F = 1;
  using F = int; // cf-fail
  return 42;
}
