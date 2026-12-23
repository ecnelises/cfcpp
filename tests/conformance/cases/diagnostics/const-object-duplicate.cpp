/* cf-test
purpose = "A storage class specifier occurs at most once."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.mutable"
*/
struct S {
  mutable mutable int n; // cf-fail
};
