/* cf-test
purpose = "A namespace-scope function template specialization cannot acquire a second specialization head."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> int f(T n) { return n; }
template<> template<> int f<int>(int n) { return n; } // cf-fail
