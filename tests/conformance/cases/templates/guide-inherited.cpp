/* cf-test
purpose = "Deduce a class template from a constructor of its direct base."
clauses = ["over.match.class.deduct", "class.inhctor.init"]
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

int main() {
  C c(42);
  static_assert(std::is_same_v<decltype(c), C<int>>);
  return c.value;
}
