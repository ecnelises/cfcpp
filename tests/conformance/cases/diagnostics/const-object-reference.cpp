/* cf-test
purpose = "A reference data member cannot be mutable."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.mutable"
*/
struct S {
  mutable int &ref; // cf-fail
};
