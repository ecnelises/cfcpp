/* cf-test
purpose = "Require a parameter attribute at the first declaration."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int f(int);
int f(int n [[indeterminate]]) { return n; } // cf-fail
