/* cf-test
purpose = "N4861 restricts repetitions of no_unique_address within a single attribute list"
clauses = ["dcl.attr.nouniqueaddr"]
mode = "accept"
[cxx20]
mode = "diagnose"
code = "E.attribute.no_unique_address"
*/
struct S {
  [[no_unique_address, no_unique_address]] int n; // cf-fail
};
