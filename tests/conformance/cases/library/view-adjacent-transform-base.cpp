/* cf-test
purpose = "The const transformed pairwise view retains access to its wrapped range."
clauses = ["range.adjacent.transform.view", "range.adjacent.transform.iterator"]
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
  int a[]{20, 22};
  const auto z = views::pairwise_transform(a, [](int x, int y) { return x + y; });
  static_assert(ranges::random_access_range<decltype(z)>);
  auto base = z.base();
  return z.size() == 1 && base.size() == 2 ? z[0] : 0;
}
