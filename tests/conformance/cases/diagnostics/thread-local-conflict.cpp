/* cf-test
purpose = "All declarations must agree on thread storage."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.thread"
*/
extern thread_local int n;
int n; // cf-fail
