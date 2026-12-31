/* cf-test
purpose = "Check a typedef introduced after a function declaration."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int main() {
  int F(int);
  typedef int F; // cf-fail
  return 42;
}
