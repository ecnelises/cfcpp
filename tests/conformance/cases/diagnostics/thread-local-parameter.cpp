/* cf-test
purpose = "A parameter cannot have thread storage duration."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.thread"
*/
void f(thread_local int i); // cf-fail
