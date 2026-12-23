/* cf-test
purpose = "Use transparent lookup in a map."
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
  std::map<Key, int, Order> m;
  m.emplace(Key(1), 42);
  return m.contains(1) && Key::made == 1 ? m.find(1)->second : 1;
}
