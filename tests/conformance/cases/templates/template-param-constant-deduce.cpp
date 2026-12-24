/* cf-test
purpose = "Convert the supplied argument to the declared parameter type."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <auto N> constexpr int size = sizeof(N);
template <template <int> auto V> int f() { return V<'a'> + 38; }
int main() { return f<size>(); }
