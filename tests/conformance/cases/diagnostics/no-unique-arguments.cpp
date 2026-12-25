/* cf-test
purpose = "Reject empty argument parentheses on no_unique_address"
clauses = ["dcl.attr.nouniqueaddr"]
mode = "diagnose"
code = "E.attribute.no_unique_address"
*/
struct S {
  [[no_unique_address()]] int n; // cf-fail
};
