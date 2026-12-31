/* cf-test
purpose = "Keep an alias of a class distinct from a tag declaration."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.decl.block"
*/
struct X {};
int main() {
  using F = X;
  int F(int); // cf-fail
  return 42;
}
