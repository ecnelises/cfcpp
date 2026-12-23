/* cf-test
purpose = "A thread data member must be static."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.thread"
*/
struct X {
  thread_local int n; // cf-fail
};
