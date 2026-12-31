/* cf-test
purpose = "Require the two arguments of a variable template to be identical."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<class, class> inline constexpr int result = 0;
template<class T> inline constexpr int result<T, T> = 42;
int main() { return 42; }
