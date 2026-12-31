/* cf-test
purpose = "Preserve the correspondence between the type and its dependent value parameter."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<class T, T n> struct Choice {};
template<class X, X m> struct Choice<X, m> {}; // cf-fail
int main() { return 42; }
