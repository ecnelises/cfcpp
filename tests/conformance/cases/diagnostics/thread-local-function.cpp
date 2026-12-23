/* cf-test
purpose = "A function declaration cannot specify thread storage."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.thread"
*/
thread_local int f(); // cf-fail
