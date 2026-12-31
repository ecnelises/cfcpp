/* cf-test
purpose = "Require a repetition before the remaining pack."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<class A, class... V> struct Choice {};
template<class T, class... V> struct Choice<T, T, V...> {};
int main() { return 42; }
