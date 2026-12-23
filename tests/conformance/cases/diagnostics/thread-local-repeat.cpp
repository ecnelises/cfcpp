/* cf-test
purpose = "A storage specifier cannot repeat thread_local."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.thread"
*/
thread_local thread_local int i; // cf-fail
