/* cf-test
purpose = "Check each declarator for a bit-field in a shared member declaration"
clauses = ["dcl.attr.nouniqueaddr", "class.bit"]
mode = "diagnose"
code = "E.attribute.no_unique_address"
*/
struct S {
  [[no_unique_address]] int n, flag : 1; // cf-fail
};
