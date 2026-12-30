/* cf-test
purpose = "Rank pair overloads after substitution of the inherited constructor set."
clauses = ["over.ics.list", "pairs.pair"]
mode = "run"
result = 42
*/
#include <utility>
template<class T> struct D {
  D() = default;
  template<class U> D(U, U) {}
};
template<class T> struct B : D<T> {
  using D<T>::D;
};
using V = B<int>;
struct K {
  int n = 42;
};
using P = std::pair<K, V>;
int f(const P &) { return 1; }
int f(P &&) { return 42; }
int main() {
  K k;
  return f({k, {}});
}
