/* cf-test
purpose = "Restrict the trailing pack of a variable template to be empty."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<class T, class... V> inline constexpr int result = 0;
template<class T> inline constexpr int result<T> = 42;
int main() { return 42; }
