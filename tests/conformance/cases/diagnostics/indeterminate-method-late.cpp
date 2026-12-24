/* cf-test
purpose = "Check a member definition against the first declaration."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
struct S {
  int f(int);
};
int S::f(int n [[indeterminate]]) { return n; } // cf-fail
