/* cf-test
purpose = "Reject a non-static data member."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
struct S {
  int n [[indeterminate]]; // cf-fail
};
