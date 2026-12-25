/* cf-test
purpose = "A function specialization cannot supply a default argument"
clauses = ["temp.expl.spec", "dcl.fct.default"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> int f(T);
template<> int f<int>(int x = 42) { return x; } // cf-fail
