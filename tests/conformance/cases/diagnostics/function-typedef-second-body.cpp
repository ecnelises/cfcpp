/* cf-test
purpose = "Reject a definition after a function declaration in the same list."
clauses = ["dcl.decl"]
mode = "diagnose"
code = "E.decl.definition"
*/
int f(int), g(int n) { // cf-fail
  return n;
}
int main() { return 42; }
