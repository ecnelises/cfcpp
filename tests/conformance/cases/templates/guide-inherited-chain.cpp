/* cf-test
purpose = "Compose deductions along two constructor using-declarations."
clauses = ["over.match.class.deduct"]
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

template <class T> struct D : C<T *> {
  using C<T *>::C;
};
int main() {
  int n = 42;
  D d(&n);
  static_assert(std::is_same_v<decltype(d), D<int>>);
  return *d.value;
}
