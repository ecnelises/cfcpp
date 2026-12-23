/* cf-test
purpose = "Merge sorted ranges during constant evaluation and retain equivalent groups."
clauses = ["flat.map.modifiers", "flat.set.modifiers", "flat.multimap.defn", "flat.multiset.modifiers"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <flat_map>
#include <flat_set>
using namespace std;
constexpr int check() {
  flat_map<int, int> m{{3, 2}, {1, 10}, {1, 10}};
  flat_multimap<int, int> mm{{2, 2}, {3, 4}};
  pair<int, int> data[]{{1, 10}, {2, 20}, {4, 22}};
  m.insert_range(sorted_unique, data);
  mm.insert_range(sorted_equivalent, data);
  flat_set<int> s{3, 2, 2};
  flat_multiset<int> ms{3, 2, 2};
  int more[]{1, 3, 4};
  s.insert_range(sorted_unique, more);
  ms.insert_range(sorted_equivalent, more);
  if (s.size() != 4 || ms.count(3) != 2 || m.size() != 4 || mm.size() != 5 ||
      mm.begin()[1].second != 2)
    return 1;
  ms.erase(2);
  auto v = move(ms).extract();
  if (!ms.empty() || v.size() != 4)
    return 2;
  auto copy = m;
  erase_if(copy, [](auto x) { return x.first == 1; });
  return copy.size() == 3 ? m.at(4) + mm.begin()[2].second : 3;
}
static_assert(check() == 42);
int main() { return check(); }
