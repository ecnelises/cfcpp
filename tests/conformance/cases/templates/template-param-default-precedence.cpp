/* cf-test
purpose = "Bind an earlier constant before evaluating a dependent default."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <int N, int M> constexpr int value = M;
template <template <int N, int M = 6 * N> auto V> int f() { return V<2 + 5>; }
int main() { return f<value>(); }
