/* cf-test
purpose = "Reject repeated class members before C++26."
clauses = ["basic.scope", "class.member.lookup"]
mode = "diagnose"
code = "E.sema"
years = [20, 23]
*/
struct X {
  int _;
  long _; // cf-fail
};
