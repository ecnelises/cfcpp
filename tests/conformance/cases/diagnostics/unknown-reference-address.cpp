/* cf-test
purpose = "Do not export the unspecified object as a constant address."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
struct X {
  int i;
};
void f(X &x) { constexpr X *p = &x; } // cf-fail
