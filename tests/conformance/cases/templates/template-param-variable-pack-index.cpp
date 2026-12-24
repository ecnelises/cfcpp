/* cf-test
purpose = "Index a template parameter pack of variable templates."
clauses = ["temp.arg.template", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <class> constexpr int a = 1;
template <class> constexpr int b = 42;
template <template <class> auto... V> int f() { return V...[1]<int>; }
int main() { return f<a, b>(); }
