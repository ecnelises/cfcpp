/* cf-test
purpose = "Use a non-explicit implicit default constructor even if the base default is explicit."
clauses = ["over.ics.list", "pairs.pair"]
mode = "run"
result = 42
*/
#include <utility>
struct D {
  explicit D(int = 0) {}
};
struct V : D {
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
