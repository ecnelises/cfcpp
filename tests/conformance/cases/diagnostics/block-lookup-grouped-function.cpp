/* cf-test
purpose = "Recognize a conflicting function inside a parenthesized declarator."
clauses = ["basic.scope.block", "dcl.ambig.res"]
mode = "diagnose"
code = "E.decl.block"
*/
int main() {
  using F = int;
  int(F(int)); // cf-fail
  return 42;
}
