/* cf-test
purpose = "Reject a second definition even if only one groups the name."
clauses = ["temp.fct", "basic.def.odr"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> T(f)(T x) { return x; }
template<class U> U f(U v) { return v; } // cf-fail
int main() { return f(42); }
