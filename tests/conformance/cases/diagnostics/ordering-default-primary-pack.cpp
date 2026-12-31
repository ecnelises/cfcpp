/* cf-test
purpose = "Reject an unchanged pack expansion."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<class...> struct Choice {};
template<class... Ts> struct Choice<Ts...> {}; // cf-fail
int main() { return 42; }
