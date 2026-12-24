/* cf-test
purpose = "Reject the attribute on a class definition."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
struct [[indeterminate]] X {}; // cf-fail
