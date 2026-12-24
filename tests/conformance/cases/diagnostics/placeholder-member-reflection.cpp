/* cf-test
purpose = "Reject reflection of an ambiguous member name."
clauses = ["basic.scope.scope", "expr.reflect"]
mode = "diagnose"
code = "E.class.ambiguous"
years = [26]
*/
struct X {
  int _;
  int _;
};
constexpr auto id = ^^X::_; // cf-fail
