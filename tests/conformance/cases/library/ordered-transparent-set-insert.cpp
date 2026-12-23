/* cf-test
purpose = "Construct a key only for successful heterogeneous insertion."
clauses = ["set.modifiers"]
mode = "run"
result = 42
hosted = true
years = [26]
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
  auto p = s.insert(42);
  auto q = s.insert(42);
  return p.second && !q.second && Key::made == 1 ? q.first->n : 0;
}
