/* cf-test
purpose = "Reject a block function redeclaring an alias of int."
clauses = ["basic.scope.block", "dcl.typedef"]
mode = "diagnose"
code = "E.decl.block"
*/
int main() {
  using F = int;
  int F(int); // cf-fail
  return 42;
}
