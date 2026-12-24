/* cf-test
purpose = "Prefer a bound variable template to an outer class template."
clauses = ["temp.arg.template", "basic.lookup.unqual"]
mode = "run"
result = 42
years = [26]
*/
template <class> struct V {};
template <class> constexpr int value = 42;
template <template <class> auto V> int read() { return V<int>; }
int main() { return read<value>(); }
