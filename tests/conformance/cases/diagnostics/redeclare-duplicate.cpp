/* cf-test
purpose = "Two definitions of the same function template must be diagnosed."
clauses = ["temp.over.link","temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
template <class T> int f(T a) { return 42; }
template <typename U> int f(U b) { return b; } // cf-fail
