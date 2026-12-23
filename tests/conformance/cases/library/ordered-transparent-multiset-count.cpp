/* cf-test
purpose = "Find and count a multiset group using an alternate key."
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
  std::multiset<Key, Order> s;
  s.emplace(21);
  s.emplace(21);
  s.emplace(35);
  const auto &c = s;
  auto p = c.equal_range(21);
  return p.first->n == 21 && p.second->n == 35 && Key::made == 3
             ? c.count(21) * 21
             : 1;
}
