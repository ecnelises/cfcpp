/* cf-test
purpose = "Reject an identity alias in a variable specialization."
clauses = ["temp.spec.partial.general", "temp.spec", "temp.alias"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.spec", "temp.alias"]
*/
template<class U> using Id = U;
template<class T> inline constexpr int result = 0;
template<class T> inline constexpr int result<Id<T>> = 42; // cf-fail
int main() { return 42; }
