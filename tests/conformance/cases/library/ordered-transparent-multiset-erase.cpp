/* cf-test
purpose = "Remove an entire equivalent group by a heterogeneous key."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_associative_heterogeneous_erasure = 202110}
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
  s.emplace(2);
  auto n = s.erase(21);
  return s.size() == 1 && Key::made == 3 ? n * 21 : 1;
}
