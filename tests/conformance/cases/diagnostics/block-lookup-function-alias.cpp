/* cf-test
purpose = "Reject a type alias following a function declaration."
clauses = ["basic.scope.block", "dcl.typedef"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int main() {
  int F(int);
  using F = int; // cf-fail
  return 42;
}
