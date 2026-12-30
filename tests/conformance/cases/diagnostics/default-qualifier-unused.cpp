/* cf-test
purpose = "Reject a parameter used in an unused default expression."
clauses = ["dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
struct S {
  int f(int E = E + 1) { return E; } // cf-fail
};
int main() { return 42; }
