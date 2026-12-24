/* cf-test
purpose = "An inner declaration does not inherit defaults from the outer function declaration."
clauses = ["dcl.fct.default", "basic.scope.block"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int = 42);
int main() {
  int f(int);
  return f(); // cf-fail
}
