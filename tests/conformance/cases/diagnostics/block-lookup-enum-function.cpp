/* cf-test
purpose = "Check an alias of an enumeration against a block function."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.decl.block"
*/
enum E { one };
int main() {
  using F = E;
  int F(int); // cf-fail
  return 42;
}
