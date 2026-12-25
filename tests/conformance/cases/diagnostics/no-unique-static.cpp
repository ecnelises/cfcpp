/* cf-test
purpose = "Reject a static data member even if a neighboring field is eligible"
clauses = ["dcl.attr.nouniqueaddr"]
mode = "diagnose"
code = "E.attribute.no_unique_address"
*/
struct S {
  [[no_unique_address]] int n;
  static int count [[no_unique_address]]; // cf-fail
};
