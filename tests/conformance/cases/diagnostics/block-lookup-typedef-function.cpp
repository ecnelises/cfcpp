/* cf-test
purpose = "Check a typedef before declaring a function with its name."
clauses = ["basic.scope.block", "dcl.typedef"]
mode = "diagnose"
code = "E.decl.block"
*/
int main() {
  typedef int F;
  int F(int); // cf-fail
  return 42;
}
