/* cf-test
purpose = "The out-of-class definition retains the member storage specifier."
clauses = ["dcl.stc"]
mode = "diagnose"
code = "E.decl.thread"
*/
struct X {
  static thread_local int n;
};
int X::n; // cf-fail
