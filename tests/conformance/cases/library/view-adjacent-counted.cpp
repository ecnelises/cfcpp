/* cf-test
purpose = "A distinct sentinel tracks the last position in the window and both signed differences."
clauses = ["range.adjacent.sentinel", "range.adjacent.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
#include <utility>
using namespace std;
int main() {
  int a[]{5, 10, 17};
  auto input = ranges::subrange(counted_iterator(a, 3), default_sentinel);
  auto z = input | views::pairwise;
  static_assert(!ranges::common_range<decltype(z)>);
  if (z.end() - z.begin() != 2 || z.begin() - z.end() != -2) return 0;
  int sum = 0;
  for (auto [x, y] : z)
    sum += x + y;
  return sum;
}
