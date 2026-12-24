/* cf-test
purpose = "Do not transfer the property to another parameter on redeclaration."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int f(int n [[indeterminate]], int);
int f(int, int n [[indeterminate]]) { return n; } // cf-fail
