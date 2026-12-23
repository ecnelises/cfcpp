/* cf-test
purpose = "A later namespace definition must agree with an earlier block extern declaration."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.thread"
*/
int get() {
  extern thread_local int n;
  return n;
}
int n; // cf-fail
