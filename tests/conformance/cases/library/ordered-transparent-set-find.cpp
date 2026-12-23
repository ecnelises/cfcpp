/* cf-test
purpose = "Look up a set key without constructing an object of key type."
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
  s.emplace(42);
  const auto &c = s;
  auto p = c.find(42);
  return c.contains(42) && p != c.end() && Key::made == 1 ? p->n : 1;
}
