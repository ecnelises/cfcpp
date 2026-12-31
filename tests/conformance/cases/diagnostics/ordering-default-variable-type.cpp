/* cf-test
purpose = "Reject an unconstrained repetition of a unary variable template."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<class> inline constexpr int result = 0;
template<class T> inline constexpr int result<T> = 42; // cf-fail
int main() { return 42; }
