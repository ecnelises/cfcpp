/* cf-test
purpose = "Use an explicit allocator with ordinary and sorted iterator pairs and empty adaptors."
clauses = ["flat.set.cons.alloc", "flat.multiset.cons.alloc", "flat.map.cons.alloc", "flat.multimap.cons.alloc"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <flat_map>
#include <flat_set>
using namespace std;
constexpr int check() {
  allocator<int> a;
  int k[]{1, 2, 3};
  pair<int, int> p[]{{1, 20}, {2, 22}};
  flat_map<int, int> m(sorted_unique, p, p + 2, less<int>{}, a);
  flat_multimap<int, int> mm(p, p + 2, a);
  flat_set<int> s(k, k + 3, less<int>{}, a);
  flat_multiset<int> ms(sorted_equivalent, k, k + 3, a);
  flat_map<int, int> empty(a);
  return empty.empty() && s.size() == ms.size() ? m.at(1) + mm.begin()[1].second
                                                : 1;
}
static_assert(check() == 42);
int main() { return check(); }
