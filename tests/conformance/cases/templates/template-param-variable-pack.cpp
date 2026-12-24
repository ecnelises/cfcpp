/* cf-test
purpose = "Expand a pack of variable template arguments."
clauses = ["temp.arg.template", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <class> constexpr int a = 6;
template <class> constexpr int b = 7;
template <template <class> auto... V> int f() { return (V<int> * ...); }
int main() { return f<a, b>(); }
