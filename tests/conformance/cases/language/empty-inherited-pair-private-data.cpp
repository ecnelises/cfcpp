/* cf-test
purpose = "Direct-list-initialize a pair whose second type inherits constructors from a non-aggregate base."
clauses = ["over.ics.list", "pairs.pair"]
mode = "run"
result = 42
*/
#include <utility>
class D {
public:
  D() = default;
  template<class T> D(T, T) {}

private:
  int m;
};
class V : public D {
public:
  using D::D;
};
struct K {
  int n = 42;
};
using P = std::pair<K, V>;
int main() {
  K k;
  P p{k, {}};
  return p.first.n;
}
