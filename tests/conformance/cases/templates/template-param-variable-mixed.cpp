/* cf-test
purpose = "Match a variable template taking type and constant arguments."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class T, int N> constexpr int value = sizeof(T) * N;
template <template <class, int> auto V> int f() { return V<short, 21>; }
int main() { return f<value>(); }
