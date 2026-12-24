/* cf-test
purpose = "Reject a qualified reference in an unevaluated operand."
clauses = ["basic.scope.scope", "class.member.lookup"]
mode = "diagnose"
code = "E.class.ambiguous"
years = [26]
*/
struct X {
  int _;
  long _;
};
using T = decltype(X::_); // cf-fail
