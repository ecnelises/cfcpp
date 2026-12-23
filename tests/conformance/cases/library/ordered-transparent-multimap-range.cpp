/* cf-test
purpose = "Query a mapped interval without converting a lookup key."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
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
  std::multimap<Key, int, Order> m;
  m.emplace(Key(2), 22);
  m.emplace(Key(1), 20);
  const auto &c = m;
  auto r = c.equal_range(1);
  return c.count(1) == 1 && Key::made == 2 ? r.first->second + r.second->second
                                           : 1;
}
