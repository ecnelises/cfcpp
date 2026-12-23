/* cf-test
purpose = "Infer unqualified keys and mapped types from input iterator values."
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
  flat_map m(p, p + 2);
  flat_multimap mm(sorted_equivalent, p, p + 2);
  static_assert(is_same_v<decltype(m), flat_map<int, long>>);
  flat_set s(x, x + 3, greater<int>());
  flat_multiset ms(sorted_equivalent, x, x + 3);
  return *s.begin() == 3 && *(ms.end() - 1) == 3 ? m[2] + mm.find(3)->second
                                                 : 1;
}
