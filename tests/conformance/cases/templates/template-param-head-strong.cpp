/* cf-test
purpose = "Allow a parameter with a stronger constraint than the argument."
clauses = ["temp.arg.template", "temp.constr.order"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept C = sizeof(T) > 1;
template <class T>
concept D = C<T> && sizeof(T) > 2;
template <C T> constexpr int n = 42;
template <template <D U> auto V> int f() { return V<int>; }
int main() { return f<n>(); }
