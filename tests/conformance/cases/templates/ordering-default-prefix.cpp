/* cf-test
purpose = "Require a first argument in a class pack."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<class...> struct Choice {};
template<class A, class... Ts> struct Choice<A, Ts...> {};
int main() { return 42; }
