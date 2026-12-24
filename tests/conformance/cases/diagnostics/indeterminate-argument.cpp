/* cf-test
purpose = "Reject an attribute argument even if it is constant."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int main() { int x [[indeterminate(42)]]; } // cf-fail
