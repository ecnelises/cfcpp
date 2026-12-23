/* cf-test
purpose = "Erase a mapped element without a temporary key."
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
  std::map<Key, int, Order> m;
  m.emplace(Key(1), 20);
  m.emplace(Key(2), 42);
  return m.erase(1) == 1 && Key::made == 2 ? m.begin()->second : 1;
}
