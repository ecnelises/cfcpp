/* cf-test
purpose = "Mutable is invalid on a parameter declaration."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.mutable"
*/
int f(mutable int n) { return n; } // cf-fail
