/* cf-test
purpose = "Reject an unconstrained repetition of a unary class template."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<class> struct Choice {};
template<class T> struct Choice<T> {}; // cf-fail
int main() { return 42; }
