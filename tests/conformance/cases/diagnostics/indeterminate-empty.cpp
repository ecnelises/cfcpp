/* cf-test
purpose = "Require the attribute to appertain to a declaration."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int main() { [[indeterminate]]; } // cf-fail
