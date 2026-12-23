/* cf-test
purpose = "Reject a this expression in the explicit object member body"
clauses = ["dcl.fct","expr.prim.this"]
mode = "diagnose"
code = "E.object.this"
years = [23,26]
*/
struct S {
  int x;
  int f(this S s) { return this->x; } // cf-fail
};
