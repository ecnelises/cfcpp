/* cf-test
purpose = "Deduce all four adaptors from braced list elements."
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
  flat_map m{pair(1, 20), pair(2, 12)};
  flat_multimap mm(sorted_equivalent, {pair(1, 22), pair(1, 23)});
  flat_set s{2, 1, 1, 3};
  flat_multiset ms(sorted_equivalent, {1, 1, 3, 4});
  return s.size() == 3 && ms.size() == 4
             ? m.begin()->second + mm.begin()->second
             : 1;
}
