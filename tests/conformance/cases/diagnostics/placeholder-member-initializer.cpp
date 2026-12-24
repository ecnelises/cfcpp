/* cf-test
purpose = "Reject an ambiguous member initializer."
clauses = ["basic.scope.scope", "class.base.init"]
mode = "diagnose"
code = "E.class.ambiguous"
years = [26]
*/
struct X {
  int _;
  long _;
  X() : _(1) {} // cf-fail
};
