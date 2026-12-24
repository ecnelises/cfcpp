/* cf-test
purpose = "Match equivalent constraints after renaming nested parameters."
clauses = ["temp.arg.template", "temp.constr.order"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept C = sizeof(T) > 1;
template <C T> constexpr int n = 42;
template <template <C U> auto V> int f() { return V<int>; }
int main() { return f<n>(); }
