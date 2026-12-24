/* cf-test
purpose = "Use a variable template through a class template parameter."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
years = [26]
*/
template <class T> constexpr int size = sizeof(T);
template <template <class> auto V> struct A {
  static constexpr int n = V<int>;
};
static_assert(A<size>::n == 4);
int main() { return A<size>::n + 38; }
