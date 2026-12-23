/* cf-test
purpose = "Reject mutable on a non-static member function."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.mutable"
*/
struct S {
  mutable int f(); // cf-fail
};
