/* cf-test
purpose = "Check local parameters in a trailing requires-expression."
clauses = ["temp.local", "expr.prim.req"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T>
void check() requires requires(int T) { T; }; // cf-fail
