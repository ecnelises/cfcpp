/* cf-test
purpose = "Distinguish an allocator from a comparison object in sorted and ordinary construction."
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
  allocator<int> a;
  vector<int> k{1, 2};
  vector<long> v{20, 22};
  flat_map m(k, v, a);
  flat_multimap mm(sorted_equivalent, k, v, less<int>{}, a);
  flat_set s(k, less<int>{}, a);
  flat_multiset ms(sorted_equivalent, k, a);
  return s == flat_set<int>{1, 2} && ms.size() == 2
             ? m.begin()->second + mm.rbegin()->second
             : 1;
}
