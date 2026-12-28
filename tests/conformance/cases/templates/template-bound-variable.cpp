/* cf-test
purpose = "Bind a dependent constant parameter of a variable template parameter."
clauses = ["temp.arg.template", "temp.param"]
years = [26]
mode = "run"
result = 42
*/
template <int N> constexpr int V = N;
template <class T, template <T> auto F> constexpr int test() { return F<42>; }
int main() { return test<int, V>(); }
