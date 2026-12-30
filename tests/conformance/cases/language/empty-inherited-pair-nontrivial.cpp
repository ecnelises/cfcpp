/* cf-test
purpose = "Keep nontrivial pair element copies viable."
clauses = ["over.ics.list", "pairs.pair"]
mode = "run"
result = 42
*/
#include <utility>
struct V {
  V() = default;
  V(const V &) {}
  ~V() {}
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
