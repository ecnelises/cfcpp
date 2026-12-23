/* cf-test
purpose = "Require a qualified-id as the direct operand of address-of"
clauses = ["dcl.fct","expr.unary.op"]
mode = "diagnose"
code = "E.object.address"
years = [23,26]
*/
struct S {
  int f(this S &);
};
auto p = &(S::f); // cf-fail
