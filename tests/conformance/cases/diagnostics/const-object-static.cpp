/* cf-test
purpose = "A static data member cannot be declared mutable."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.mutable"
*/
struct S {
  mutable static int n; // cf-fail
};
