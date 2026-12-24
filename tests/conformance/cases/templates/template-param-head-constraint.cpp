/* cf-test
purpose = "Allow a constrained parameter to match an unconstrained argument."
clauses = ["temp.arg.template", "temp.constr.order"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept C = sizeof(T) > 1;
template <class T> constexpr int n = 42;
template <template <C U> auto V> int f() { return V<int>; }
int main() { return f<n>(); }
