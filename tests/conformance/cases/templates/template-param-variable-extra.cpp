/* cf-test
purpose = "Accept an argument template with an extra defaulted parameter."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class T, class U = short> constexpr int value = sizeof(U);
template <template <class> auto V> int f() { return V<int> + 40; }
int main() { return f<value>(); }
