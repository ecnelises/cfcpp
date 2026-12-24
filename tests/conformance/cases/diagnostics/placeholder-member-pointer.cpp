/* cf-test
purpose = "Reject the address of an ambiguous member."
clauses = ["basic.scope.scope", "class.member.lookup"]
mode = "diagnose"
code = "E.class.ambiguous"
years = [26]
*/
struct X {
  int _;
  long _;
};
auto p = &X::_; // cf-fail
