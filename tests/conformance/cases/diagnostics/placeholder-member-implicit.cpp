/* cf-test
purpose = "Reject an implicit reference to repeated members."
clauses = ["basic.scope.scope", "class.member.lookup"]
mode = "diagnose"
code = "E.class.ambiguous"
years = [26]
*/
struct X {
  int _;
  long _;
  int f() { return _; } // cf-fail
};
