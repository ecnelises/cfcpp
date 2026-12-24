/* cf-test
purpose = "Choose a partial specialization after matching the primary."
clauses = ["temp.arg.template", "temp.spec.partial"]
mode = "run"
result = 42
years = [26]
*/
template <class T> constexpr int value = 2;
template <class T> constexpr int value<T *> = 40;
template <template <class> auto V> int f() { return V<int> + V<int *>; }
int main() { return f<value>(); }
