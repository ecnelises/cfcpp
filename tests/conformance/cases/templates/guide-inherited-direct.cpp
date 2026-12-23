/* cf-test
purpose = "Prefer a direct guide when the corresponding parameter types match."
clauses = ["over.match.class.deduct", "over.match.best.general"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>

template <class T> struct B {
  T value;
  B(T x) : value(x) {}
};
template <class T> struct C : B<T> {
  using B<T>::B;
};

B(int) -> B<char>;
C(int) -> C<short>;
int main() {
  C c(42);
  static_assert(std::is_same_v<decltype(c), C<short>>);
  return c.value;
}
