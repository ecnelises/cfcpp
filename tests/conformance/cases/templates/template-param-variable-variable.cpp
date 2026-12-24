/* cf-test
purpose = "Instantiate one variable template through another."
clauses = ["temp.arg.template", "temp.decls.general"]
mode = "run"
result = 42
years = [26]
*/
template <class> constexpr int value = 42;
template <template <class> auto V> constexpr int result = V<int>;
static_assert(result<value> == 42);
int main() { return result<value>; }
