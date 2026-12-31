/* cf-test
purpose = "Keep a default on the primary from changing parameter correspondence."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<int N = 0> struct Choice {};
template<int M> struct Choice<M> {}; // cf-fail
int main() { return 42; }
