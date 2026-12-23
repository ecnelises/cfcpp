/* cf-test
purpose = "A typedef cannot specify thread storage."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.thread"
*/
typedef thread_local int X; // cf-fail
