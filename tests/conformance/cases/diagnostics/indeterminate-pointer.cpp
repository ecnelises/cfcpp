/* cf-test
purpose = "Reject the attribute as a pointer type qualifier."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int main() { int *[[indeterminate]] p; } // cf-fail
