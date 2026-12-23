/* cf-test
purpose = "A thread declaration at block scope cannot be inline."
clauses = ["dcl.inline", "dcl.stc"]
mode = "diagnose"
code = "E.decl.block"
*/
int get() {
  inline thread_local int n; // cf-fail
  return n;
}
