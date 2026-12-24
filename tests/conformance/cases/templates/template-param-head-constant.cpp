/* cf-test
purpose = "Accept a default for a constant in the parameter head."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <int N> constexpr int n = N;
template <template <int = 42> auto V> int f() { return V<>; }
int main() { return f<n>(); }
