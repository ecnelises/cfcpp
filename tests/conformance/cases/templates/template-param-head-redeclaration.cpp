/* cf-test
purpose = "Match a renamed variable template parameter on redeclaration."
clauses = ["temp.arg.template", "temp.over.link"]
mode = "run"
result = 42
years = [26]
*/
template <class> constexpr int n = 42;
template <template <class> auto V> int f();
template <template <class> auto W> int f() { return W<int>; }
int main() { return f<n>(); }
