/* cf-test
purpose = "Reject a function name reused for an alias of its own type."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int main() {
  int F(int);
  using F = decltype(F); // cf-fail
  return 42;
}
