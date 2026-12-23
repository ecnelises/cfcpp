/* cf-test
purpose = "Rebind a range constructor allocator independently to each column."
clauses = ["flat.map.cons", "flat.set.cons", "flat.multimap.cons", "flat.multiset.cons"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <flat_map>
#include <flat_set>
using namespace std;
int main() {
  pair<const int, long> p[]{{2, 20}, {3, 22}};
  int x[]{1, 2, 3};
  flat_map m(from_range, p);
  flat_multimap mm(from_range, p, allocator<int>());
  static_assert(is_same_v<decltype(m), flat_map<int, long>>);
  static_assert(is_same_v<decltype(mm), flat_multimap<int, long>>);
  flat_set s(from_range, x, greater<int>(), allocator<int>());
  flat_multiset ms(from_range, x);
  return *s.begin() == 3 && *(ms.end() - 1) == 3 ? m[2] + mm.find(3)->second
                                                 : 1;
}
