/* cf-test
purpose = "Reject the attribute on a function type."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int f() [[indeterminate]]; // cf-fail
