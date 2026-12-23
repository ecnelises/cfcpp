/* cf-test
purpose = "Copy through an alias with a nested template argument."
clauses = ["over.match.class.deduct"]
mode = "run"
result = 42
*/
#include <type_traits>

template <class T> struct A {
  T n;
  A(T x) : n(x) {}
};

template <class T> using Ptr = A<T *>;
int main() {
  int n = 42;
  A<int *> a(&n);
  Ptr b(a);
  static_assert(std::is_same_v<decltype(b), A<int *>>);
  return *b.n;
}
