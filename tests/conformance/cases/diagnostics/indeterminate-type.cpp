/* cf-test
purpose = "Reject an attribute appertaining to int."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int main() { int [[indeterminate]] x; } // cf-fail
