/* cf-test
purpose = "Assign an existing mapping without constructing a key."
clauses = ["map.modifiers"]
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
  auto p = m.insert_or_assign(1, 20);
  auto q = m.insert_or_assign(1, 42);
  return p.second && !q.second && Key::made == 1 ? q.first->second : 1;
}
