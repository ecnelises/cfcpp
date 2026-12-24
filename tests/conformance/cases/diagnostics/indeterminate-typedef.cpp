/* cf-test
purpose = "Reject a typedef declaration."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int main() { typedef int T [[indeterminate]]; } // cf-fail
