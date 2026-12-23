/* cf-test
purpose = "Avoid materializing keys for transparent lookup, unsuccessful insertion and erasure."
clauses = ["flat.map.access", "flat.map.modifiers", "flat.set.modifiers", "flat.multiset.defn", "flat.multimap.defn"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <flat_map>
#include <flat_set>
using namespace std;
struct Key {
  int n;
  static inline int built;
  explicit Key(int v) : n(v) { ++built; }
  Key(Key &&) = default;
  Key &operator=(Key &&) = default;
};
struct Cmp {
  using is_transparent = void;
  bool operator()(const Key &a, const Key &b) const { return a.n < b.n; }
  bool operator()(int a, const Key &b) const { return a < b.n; }
  bool operator()(const Key &a, int b) const { return a.n < b; }
};
int main() {
  flat_map<Key, int, Cmp> m;
  if (!m.try_emplace(6, 20).second || m.try_emplace(6, 0).second ||
      m.at(6) != 20)
    return 1;
  if (m.insert_or_assign(6, 22).second || m[6] != 22 || Key::built != 1)
    return 2;
  auto it = m.try_emplace(m.cbegin(), 2, 20);
  const auto &c = m;
  if (it != m.begin() || c.at(2) != 20 || c.find(6) != it + 1 ||
      c.lower_bound(3) != it + 1 || c.upper_bound(2) != it + 1)
    return 3;
  flat_set<Key, Cmp> s;
  s.insert(2);
  s.insert(s.end(), 2);
  if (s.insert(2).second || s.erase(3) || s.erase(2) != 1 || Key::built != 3)
    return 4;
  flat_multiset<Key, Cmp> ms;
  ms.emplace(5);
  ms.emplace(5);
  flat_multimap<Key, int, Cmp> mm;
  mm.emplace(Key(7), 4);
  mm.emplace(Key(7), 5);
  if (ms.count(5) != 2 || mm.count(7) != 2 || ms.erase(5) != 2 ||
      mm.erase(7) != 2 || Key::built != 7)
    return 5;
  return c.at(2) + c.at(6);
}
