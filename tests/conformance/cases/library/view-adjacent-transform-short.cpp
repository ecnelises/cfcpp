/* cf-test
purpose = "A projection is never invoked when the range is shorter than the window."
clauses = ["range.adjacent.transform.view"]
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
  auto z = views::adjacent_transform<3>(a, [](int x, int y, int z) { return x + y + z; });
  return z.empty() && z.size() == 0 ? 42 : 0;
}
