/* cf-test
purpose = "The transformed window sentinel preserves signed distance and end detection."
clauses = ["range.adjacent.transform.sentinel", "range.adjacent.transform.iterator"]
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
  auto r = ranges::subrange(counted_iterator(a, 3), default_sentinel);
  auto z = r | views::pairwise_transform([](int i, int j) { return i + j; });
  static_assert(!ranges::common_range<decltype(z)>);
  int sum = 0;
  for (int x : z) sum += x;
  return z.end() - z.begin() == 2 ? sum : 0;
}
