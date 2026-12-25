/* cf-test
purpose = "Reject no_unique_address on a member function"
clauses = ["dcl.attr.nouniqueaddr"]
mode = "diagnose"
code = "E.attribute.no_unique_address"
*/
struct S {
  [[no_unique_address]] int value() const; // cf-fail
};
