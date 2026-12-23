/* cf-test
purpose = "Keep a constructor template parameter eligible for forwarding."
clauses = ["over.match.class.deduct", "temp.deduct.call"]
mode = "run"
result = 42
*/
#include <type_traits>

template <class T> struct A {
  int n;
  template <class U> A(T &&x, U &&y) : n(x + y) {
    static_assert(std::is_same_v<decltype(y), int &>);
  }
};
int main() {
  int i = 2;
  A a(40, i);
  static_assert(std::is_same_v<decltype(a), A<int>>);
  return a.n;
}
