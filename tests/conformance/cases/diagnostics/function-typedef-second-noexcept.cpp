/* cf-test
purpose = "Reject a non-throwing definition after another declarator."
clauses = ["dcl.decl"]
mode = "diagnose"
code = "E.decl.definition"
*/
int f(int), g(int n) noexcept { // cf-fail
  return n;
}
int main() { return 42; }
