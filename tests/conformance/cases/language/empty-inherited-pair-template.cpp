/* cf-test
purpose = "Copy-list-initialize a pair using a dependent constructor using-declaration."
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
int main() {
  K k;
  P p = {k, {}};
  return p.first.n;
}
