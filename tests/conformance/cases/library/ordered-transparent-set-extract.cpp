/* cf-test
purpose = "Extract a set node using a distinct key type."
clauses = ["associative.reqmts","container.node.observers"]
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
  std::set<Key, Order> s;
  s.emplace(42);
  auto n = s.extract(42);
  return n && s.empty() && Key::made == 1 ? n.value().n : 1;
}
