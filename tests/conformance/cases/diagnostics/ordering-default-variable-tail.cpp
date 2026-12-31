/* cf-test
purpose = "Reject an unchanged fixed argument followed by a pack."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<class, class...> inline constexpr int result = 0;
template<class T, class... Ts> inline constexpr int result<T, Ts...> = 42; // cf-fail
int main() { return 42; }
