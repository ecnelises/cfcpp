/* cf-test
purpose = "Reject a static data member declaration."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
struct S {
  static int n [[indeterminate]]; // cf-fail
};
