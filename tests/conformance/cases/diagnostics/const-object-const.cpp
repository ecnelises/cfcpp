/* cf-test
purpose = "A mutable data member cannot have a top-level const qualification."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.mutable"
*/
struct S {
  mutable const int n; // cf-fail
};
