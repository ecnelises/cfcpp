/* cf-test
purpose = "Copy an unmatched input to a write-only inserter."
clauses = ["set.difference"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <vector>
int main() {
  int a[] = {1, 2, 3, 40};
  std::vector<int> v;
  auto r = std::ranges::set_difference(a, a + 4, a, a, std::back_inserter(v));
  return r.in == a + 4 && v.size() == 4 ? v[1] + v[3] : 1;
}
