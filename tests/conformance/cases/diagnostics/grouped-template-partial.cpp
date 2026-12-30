/* cf-test
purpose = "A grouped template-id does not allow partial specialization of a function template."
clauses = ["temp.fct", "temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> T(f)(T x) { return x; }
template<class T> T(f<T *>)(T *x) { return *x; } // cf-fail
int main() {}
