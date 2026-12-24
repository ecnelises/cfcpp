/* cf-test
purpose = "Use an auto parameter in both argument and parameter heads."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <auto I> constexpr auto val = I;
template <template <auto> auto V> int f() { return V<42>; }
int main() { return f<val>(); }
