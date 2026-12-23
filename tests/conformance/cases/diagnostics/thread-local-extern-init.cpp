/* cf-test
purpose = "A block extern declaration cannot define a thread object."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.block"
*/
int f() {
  extern thread_local int i = 3; // cf-fail
  return i;
}
