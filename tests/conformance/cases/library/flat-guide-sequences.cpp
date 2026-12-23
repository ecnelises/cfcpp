/* cf-test
purpose = "Retain the supplied sequence types for both columns and sorted multisets."
clauses = ["flat.map.cons", "flat.set.cons", "flat.multimap.cons", "flat.multiset.cons"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <deque>
#include <flat_map>
#include <flat_set>
using namespace std;
int main() {
  vector<int> ks{1, 2, 3};
  deque<long> vs{9, 10, 11};
  flat_map m(ks, vs);
  static_assert(
      is_same_v<decltype(m),
                flat_map<int, long, less<int>, vector<int>, deque<long>>>);
  flat_multimap mm(sorted_equivalent, ks, vs, less<int>{});
  flat_set s(ks);
  flat_multiset ms(sorted_equivalent, vs);
  static_assert(
      is_same_v<decltype(ms), flat_multiset<long, less<long>, deque<long>>>);
  return m.at(2) + mm.begin()->second + *s.rbegin() + *ms.begin() +
         *ms.rbegin();
}
