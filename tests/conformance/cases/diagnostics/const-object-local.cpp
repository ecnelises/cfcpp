/* cf-test
purpose = "A local variable cannot be declared mutable."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.mutable"
*/
int main() {
  mutable int n = 42; // cf-fail
  return n;
}
