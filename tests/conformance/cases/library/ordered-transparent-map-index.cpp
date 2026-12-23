/* cf-test
purpose = "Reuse a mapped value through a heterogeneous subscript."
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
  m[1] = 20;
  m[1] += 22;
  return Key::made == 1 ? m.at(1) : 1;
}
