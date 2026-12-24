/* cf-test
purpose = "Reject a pack expansion of the attribute."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int main() { int n [[indeterminate...]]; } // cf-fail
