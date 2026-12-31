/* cf-test
purpose = "Reject an unchanged integer template argument."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<int N> struct Choice {};
template<int M> struct Choice<M> {}; // cf-fail
int main() { return 42; }
