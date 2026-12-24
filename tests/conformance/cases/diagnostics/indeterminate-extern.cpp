/* cf-test
purpose = "Reject a declaration with external linkage."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int main() { extern int n [[indeterminate]]; } // cf-fail
