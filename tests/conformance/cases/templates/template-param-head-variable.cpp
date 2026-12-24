/* cf-test
purpose = "Apply an inner default in a variable template parameter declaration."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class T> constexpr int n = sizeof(T);
template <template <class = short> auto V> int f() { return V<> + 40; }
int main() { return f<n>(); }
