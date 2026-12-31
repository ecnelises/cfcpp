/* cf-test
purpose = "Limit a deduced class constant parameter to int."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<auto V> struct Choice {};
template<int N> struct Choice<N> {};
int main() { return 42; }
