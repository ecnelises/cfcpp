/* cf-test
purpose = "Allow a cv-qualified specialization."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<class T> inline constexpr int result = 0;
template<class T> inline constexpr int result<T const> = 42;
int main() { return 42; }
