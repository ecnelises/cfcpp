/* cf-test
purpose = "Extract a multimap node without creating a key."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_associative_heterogeneous_erasure = 202110}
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
  m.emplace(Key(9), 42);
  auto n = m.extract(9);
  return n && m.empty() && Key::made == 1 ? n.mapped() : 1;
}
