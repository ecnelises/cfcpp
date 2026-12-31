/* cf-test
purpose = "Detect a function declared using a function type alias."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int main() {
  using Fn = int();
  Fn F;
  using F = int; // cf-fail
  return 42;
}
