/* cf-test
purpose = "Project a user-defined guide onto the derived class."
clauses = ["over.match.class.deduct", "temp.deduct.guide"]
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
int main() {
  C c{42};
  static_assert(std::is_same_v<decltype(c), C<char>>);
  return c.value;
}
