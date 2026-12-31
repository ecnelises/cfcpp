/* cf-test
purpose = "Reject a class alias sharing a function name."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
struct X {};
int main() {
  int F(int);
  using F = X; // cf-fail
  return 42;
}
