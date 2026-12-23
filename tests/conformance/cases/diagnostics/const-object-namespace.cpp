/* cf-test
purpose = "Mutable requires a non-static data member."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.mutable"
*/
mutable int n; // cf-fail
