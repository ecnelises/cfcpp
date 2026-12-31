/* cf-test
purpose = "Detect a collision with a pointer typedef."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.decl.block"
*/
int main() {
  using F = int *;
  int F(int); // cf-fail
  return 42;
}
