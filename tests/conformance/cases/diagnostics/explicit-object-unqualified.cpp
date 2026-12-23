/* cf-test
purpose = "Reject address-of applied to an unqualified member name"
clauses = ["dcl.fct","expr.unary.op"]
mode = "diagnose"
code = "E.object.address"
years = [23,26]
*/
struct S {
  int f(this S &);
  int g() {
    auto p = &f; // cf-fail
    return 0;
  }
};
