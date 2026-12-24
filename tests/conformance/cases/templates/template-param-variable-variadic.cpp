/* cf-test
purpose = "Accept variable template arguments with a parameter pack."
clauses = ["temp.arg.template", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <class... T> constexpr int size = sizeof...(T);
template <template <class, class> auto V> int f() { return V<int, char> + 40; }
int main() { return f<size>(); }
