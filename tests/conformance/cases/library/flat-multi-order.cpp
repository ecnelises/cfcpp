/* cf-test
purpose = "Keep equivalent elements in insertion order and honor positions within an equivalent range."
clauses = ["flat.multimap.cons", "flat.multimap.defn", "flat.multiset.modifiers"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <flat_map>
#include <flat_set>
using namespace std;
int main() {
  flat_multimap<int, int> m{{2, 11}, {1, 2}, {2, 12}, {0, 0}};
  m.emplace(2, 14);
  m.emplace_hint(m.begin() + 4, 2, 13);
  m.insert(m.begin(), {2, 10});
  m.insert(sorted_equivalent, {{1, 4}, {2, 15}, {2, 16}, {4, 0}});
  m.insert({{4, 4}, {2, 17}, {3, 3}, {2, 18}});
  auto [a, b] = m.equal_range(2);
  if (b - a != 9 || m.count(1) != 2 || a->first != 2 || b->first != 3)
    return 1;
  for (int i = 0; i < 9; ++i)
    if (a[i].second != 10 + i)
      return 2;
  flat_multiset<int> s{1, 3, 2, 2, 4};
  auto j = s.emplace_hint(s.cbegin() + 2, 2);
  if (j != s.begin() + 2 || s.erase(2) != 3 || s.contains(2))
    return 3;
  return m.erase(2) == 9 && m.size() == 6 && s.size() == 3 ? 42 : 4;
}
