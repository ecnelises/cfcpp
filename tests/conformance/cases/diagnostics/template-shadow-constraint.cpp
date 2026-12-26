/* cf-test
purpose = "A requires-expression binds local parameters even in an unused template head."
clauses = ["temp.local", "expr.prim.req"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T>
  requires requires(int T) { T; } // cf-fail
void check();
