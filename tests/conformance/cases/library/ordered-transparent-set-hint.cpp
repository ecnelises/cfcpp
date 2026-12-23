/* cf-test
purpose = "Skip conversion on duplicate hinted insertion."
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
  auto i = s.insert(s.end(), 42);
  auto j = s.insert(i, 42);
  return i == j && Key::made == 1 ? j->n : 1;
}
