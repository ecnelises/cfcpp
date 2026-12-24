/* cf-test
purpose = "Reject a leading attribute on a namespace variable."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
[[indeterminate]] int n; // cf-fail
