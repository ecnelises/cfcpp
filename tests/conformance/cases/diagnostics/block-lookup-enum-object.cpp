/* cf-test
purpose = "Check an alias of an enumeration against a local object."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
enum E { one };
int main() {
  using F = E;
  int F = 42; // cf-fail
  return 42;
}
