/* cf-test
purpose = "Skip the list phase while honoring a user-defined copy guide."
clauses = ["over.match.class.deduct"]
mode = "run"
result = 42
*/
#include <type_traits>

#include <initializer_list>
template <class T> struct A {
  int n;
  A(int x) : n(x) {}
  template <class U> A(const A<U> &x) : n(x.n) {}
  A(std::initializer_list<T>) : n(1) {}
};
template <class T> A(A<T>) -> A<short>;
int main() {
  A<int> x(42);
  A a{x};
  static_assert(std::is_same_v<decltype(a), A<short>>);
  return a.n;
}
