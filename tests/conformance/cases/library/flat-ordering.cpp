/* cf-test
purpose = "Compare lexicographically by value and compare keys through value_comp."
clauses = ["flat.map.defn", "flat.set.defn", "flat.multimap.defn", "flat.multiset.defn"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <flat_map>
#include <flat_set>
using namespace std;
int main() {
  flat_set<int, greater<int>> s{1, 2}, t{3};
  if (!(s < t) || !(s.value_comp()(2, 1)) || !s.key_comp()(3, 2))
    return 1;
  flat_map<int, int> a{{1, 1}, {2, 2}}, b{{1, 1}, {2, 3}};
  auto cmp = a.value_comp();
  if (!cmp(*a.begin(), *a.rbegin()) || cmp(*a.rbegin(), *b.rbegin()))
    return 2;
  if (!(a < b) || a == b || (a <=> b) >= 0)
    return 3;
  flat_multiset<int> x{2, 1, 2}, y{1, 2};
  flat_multimap<int, int> p{{1, 1}, {1, 2}}, q{{1, 1}, {1, 2}};
  if (!(y < x) || p != q || x == y)
    return 4;
  return (p <=> q) == 0 ? 42 : 5;
}
