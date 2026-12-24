/* cf-test
purpose = "Taking a function address does not retain the source declaration defaults."
clauses = ["dcl.fct.default", "basic.scope.block"]
mode = "diagnose"
code = "E.sema"
*/
int f(int n = 42) { return n; }
int main() {
  int (*p)(int) = &f;
  return p(); // cf-fail
}
