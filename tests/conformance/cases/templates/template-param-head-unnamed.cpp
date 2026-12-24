/* cf-test
purpose = "Preserve a constraint on an unnamed type parameter."
clauses = ["temp.arg.template", "temp.constr.order"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept C = sizeof(T) > 1;
template <C> constexpr int n = 42;
template <template <C> auto V> int f() { return V<int>; }
int main() { return f<n>(); }
