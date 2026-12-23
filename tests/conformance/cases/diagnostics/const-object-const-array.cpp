/* cf-test
purpose = "Mutable cannot qualify an array of const elements."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.mutable"
*/
struct S {
  mutable const int c[3]; // cf-fail
};
