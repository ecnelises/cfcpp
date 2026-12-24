/* cf-test
purpose = "Reject an ambiguous member designator."
clauses = ["basic.scope.scope", "dcl.init.aggr"]
mode = "diagnose"
code = "E.class.ambiguous"
years = [26]
*/
struct X {
  int _;
  long _;
};
X x{._ = 42}; // cf-fail
