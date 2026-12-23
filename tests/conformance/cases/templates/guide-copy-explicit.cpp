/* cf-test
purpose = "A user guide of equal specialization beats the copy deduction candidate."
clauses = ["over.match.class.deduct"]
mode = "run"
result = 42
*/
#include <type_traits>

template <class T> struct A {
  T n;
  A(T x) : n(x) {}
};

template <class T> A(A<T>) -> A<A<T>>;
int main() {
  A<int> a(42);
  A b = a;
  static_assert(std::is_same_v<decltype(b), A<A<int>>>);
  return b.n.n;
}
