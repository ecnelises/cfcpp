/* cf-test
purpose = "Reject an attribute on a namespace variable."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int n [[indeterminate]]; // cf-fail
