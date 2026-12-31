/* cf-test
purpose = "Detect an identity specialization of a deduced constant parameter."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<auto V> inline constexpr int result = 0;
template<auto X> inline constexpr int result<X> = 42; // cf-fail
int main() { return 42; }
