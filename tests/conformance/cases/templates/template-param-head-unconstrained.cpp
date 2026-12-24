/* cf-test
purpose = "Ignore an argument constraint when matching an unconstrained parameter."
clauses = ["temp.arg.template", "temp.constr.order"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept C = sizeof(T) > 1;
template <C T> constexpr int n = 42;
template <template <class U> auto V> int f() { return V<int>; }
int main() { return f<n>(); }
