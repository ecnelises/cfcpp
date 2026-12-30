/* cf-test
purpose = "A pair element without a default constructor can use its list constructor."
clauses = ["over.ics.list", "pairs.pair"]
mode = "run"
result = 42
*/
#include <utility>
#include <initializer_list>
struct V {
  V(std::initializer_list<int>) {}
};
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
