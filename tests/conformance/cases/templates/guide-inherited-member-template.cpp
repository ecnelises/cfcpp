/* cf-test
purpose = "Keep independent parameters of a constructor template after projection."
clauses = ["over.match.class.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>

template <class T> struct A {
  int n;
  template <class U>
  A(T x, U y)
    requires(sizeof(U) == 1)
      : n(x + y) {}
};
template <class U> struct D : A<U> {
  using A<U>::A;
};
int main() {
  D d(40, char(2));
  static_assert(std::is_same_v<decltype(d), D<int>>);
  return d.n;
}
