/* cf-test
purpose = "Reject a function definition after an object declarator."
clauses = ["dcl.decl"]
mode = "diagnose"
code = "E.decl.definition"
*/
int n = 1, f(int x) { // cf-fail
  return x;
}
int main() { return 42; }
