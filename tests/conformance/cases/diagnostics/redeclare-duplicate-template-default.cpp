/* cf-test
purpose = "A template argument cannot have two default specifications."
clauses = ["temp.over.link","temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
template <class T = int> int f(T);
template <class X = int> int f(X x) { return x; } // cf-fail
