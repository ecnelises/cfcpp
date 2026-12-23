/* cf-test
purpose = "A function parameter cannot have two default argument specifications."
clauses = ["temp.over.link","dcl.fct.default"]
mode = "diagnose"
code = "E.template.redecl"
*/
template <class T> int f(T, int n = 1);
template <class Y> int f(Y, int k = 1) { return k; } // cf-fail
