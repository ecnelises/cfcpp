/* cf-test
purpose = "Permit an abbreviated class specialization that fixes the second argument."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<class T, class U = T> struct Choice {};
template<class T> struct Choice<T> {};
int main() { return 42; }
