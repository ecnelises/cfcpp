/* cf-test
purpose = "Require an object for an evaluated use of a non-static field"
clauses = ["dcl.fct","expr.prim.id.general"]
mode = "diagnose"
code = "E.object.field"
years = [23,26]
*/
struct S {
  int x;
  int f(this S s) { return x; } // cf-fail
};
