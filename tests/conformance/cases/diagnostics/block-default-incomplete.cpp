/* cf-test
purpose = "Check for a missing trailing argument after merging all declarations in the block."
clauses = ["dcl.fct.default", "basic.scope.block"]
mode = "diagnose"
code = "E.param.default"
*/
int main() {
  int f(int = 42, int n); // cf-fail
}
