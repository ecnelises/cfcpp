/* cf-test
purpose = "Access existing keys through const and mutable heterogeneous at."
clauses = ["map.access"]
mode = "run"
result = 42
hosted = true
years = [26]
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
  m.emplace(Key(7), 20);
  m.at(7) += 22;
  const auto &c = m;
  return Key::made == 1 ? c.at(7) : 1;
}
