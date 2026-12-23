/* cf-test
purpose = "Use transparent comparison in both bound directions."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
struct Key {
  int n;
  static inline int made;
  explicit Key(int v) : n(v) { ++made; }
};
struct Order {
  using is_transparent = void;
  bool operator()(const Key &a, const Key &b) const { return a.n < b.n; }
  bool operator()(const Key &a, int b) const { return a.n < b; }
  bool operator()(int a, const Key &b) const { return a < b.n; }
};
int main() {
  std::set<Key, Order> s;
  s.emplace(20);
  s.emplace(22);
  auto p = s.lower_bound(19);
  auto q = s.upper_bound(20);
  return Key::made == 2 ? p->n + q->n : 1;
}
