/* cf-test
purpose = "A default cannot be repeated in the same block even when the expressions match."
clauses = ["dcl.fct.default", "basic.scope.block"]
mode = "diagnose"
code = "E.param.default"
*/
int main() {
  int f(int = 42);
  int f(int = 42); // cf-fail
}
