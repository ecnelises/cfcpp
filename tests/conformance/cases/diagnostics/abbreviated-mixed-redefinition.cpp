/* cf-test
purpose = "An abbreviated definition cannot redefine a template written with an explicit parameter."
clauses = ["dcl.fct", "temp.over.link", "basic.def.odr"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> int value(T n) { return n; }
int value(auto x) { return x; } // cf-fail
