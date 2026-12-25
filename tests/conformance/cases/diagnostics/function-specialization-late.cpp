/* cf-test
purpose = "Diagnose a specialization after a use that instantiated its primary definition"
clauses = ["temp.expl.spec", "temp.inst"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> int f(T x) { return x; }
int use() { return f(2); }
template<> int f<int>(int) { return 42; } // cf-fail
