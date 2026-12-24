/* cf-test
purpose = "Reject empty attribute argument parentheses."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int main() { [[indeterminate()]] int x; } // cf-fail
