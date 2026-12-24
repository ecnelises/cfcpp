/* cf-test
purpose = "Reject an attribute applied to the declared function."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int f [[indeterminate]] (); // cf-fail
