/* cf-test
purpose = "Reject an attribute on a return statement."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int main() { [[indeterminate]] return 42; } // cf-fail
