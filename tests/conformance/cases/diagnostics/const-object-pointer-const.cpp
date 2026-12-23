/* cf-test
purpose = "The pointer object must not be const when declared mutable."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.mutable"
*/
struct S {
  mutable int *const p; // cf-fail
};
