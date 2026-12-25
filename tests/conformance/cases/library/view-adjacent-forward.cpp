/* cf-test
purpose = "Common forward-only ranges use a window of end iterators as their end."
clauses = ["range.adjacent.iterator", "range.adjacent.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
#include <utility>
#include <forward_list>
using namespace std;
int main() {
  forward_list<int> a{5, 10, 17};
  auto z = views::pairwise(a);
  static_assert(ranges::common_range<decltype(z)>);
  static_assert(ranges::forward_range<decltype(z)>);
  static_assert(!ranges::bidirectional_range<decltype(z)>);
  int sum = 0;
  for (auto [x, y] : z)
    sum += x + y;
  return sum;
}
