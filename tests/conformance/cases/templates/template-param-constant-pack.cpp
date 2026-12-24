/* cf-test
purpose = "Preserve the declared type for each element in a non-type pack."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <auto... N> constexpr int size = (sizeof(N) + ...);
template <template <int...> auto V> int f() { return V<'x', 'y'> + 34; }
int main() { return f<size>(); }
