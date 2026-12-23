/* cf-test
purpose = "A nontemplate guide can determine the argument of a template alias."
clauses = ["over.match.class.deduct", "temp.alias"]
mode = "run"
result = 42
*/
#include <type_traits>

template <class T> struct B {
  T value;
  B(T x) : value(x) {}
};
template <class T> struct C : B<T> {
  using B<T>::B;
};

B(int) -> B<short>;
template <class T> using A = B<T>;
int main() {
  A a(42);
  static_assert(std::is_same_v<decltype(a), B<short>>);
  return a.value;
}
