/* cf-test
purpose = "An alias of a matching function type still conflicts with the function."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.decl.block"
*/
int main() {
  using F = int(int);
  int F(int); // cf-fail
  return 42;
}
