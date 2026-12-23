/* cf-test
purpose = "Reject implicit decay of the qualified member name"
clauses = ["dcl.fct","expr.prim.id.general"]
mode = "diagnose"
code = "E.object.address"
years = [23,26]
*/
struct S {
  int f(this S &);
};
auto p = S::f; // cf-fail
