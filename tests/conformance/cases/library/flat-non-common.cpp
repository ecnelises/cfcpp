/* cf-test
purpose = "Construct and insert from non-common views."
clauses = ["flat.set.cons", "flat.map.cons", "flat.multiset.cons", "flat.multimap.cons"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <flat_map>
#include <flat_set>
#include <ranges>
using namespace std;
int main() {
  int keys[]{3, 2, 1, 2};
  pair<int, int> data[]{{3, 20}, {1, 22}, {3, 20}};
  auto k = ranges::subrange(counted_iterator(keys, 4), default_sentinel);
  auto v = ranges::subrange(counted_iterator(data, 3), default_sentinel);
  flat_map<int, int> m(from_range, v);
  flat_set<int> s(from_range, k);
  flat_multiset<int> ms;
  ms.insert_range(k);
  flat_multimap<int, int> mm;
  mm.insert_range(v);
  if (ms.count(2) != 2 || mm.count(3) != 2 || s.size() != 3 || m.size() != 2)
    return 1;
  return m.at(1) + m.at(3);
}
