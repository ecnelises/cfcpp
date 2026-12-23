/* cf-test
purpose = "Preserve the element type when copying an aggregate from its specialization."
clauses = ["over.match.class.deduct"]
mode = "run"
result = 42
*/
#include <type_traits>

template <class T> struct A {
  T n;
};
int main() {
  A x{42};
  A y{x};
  static_assert(std::is_same_v<decltype(y), A<int>>);
  return y.n;
}
