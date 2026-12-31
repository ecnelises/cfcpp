/* cf-test
purpose = "Compare every argument even when the primary has chained defaults."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<class T, class U = T, class V = U *> inline constexpr int result = 0;
template<class A, class B, class C> inline constexpr int result<A, B, C> = 42; // cf-fail
int main() { return 42; }
