/* cf-test
purpose = "Reject an unchanged reference template argument."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<int &I> inline constexpr int result = 0;
template<int &N> inline constexpr int result<N> = 42; // cf-fail
int main() { return 42; }
