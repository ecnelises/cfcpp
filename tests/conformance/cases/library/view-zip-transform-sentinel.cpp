/* cf-test
purpose = "Use the inner zip sentinel to end a transformed unbounded sequence."
clauses = ["range.zip.transform.sentinel", "range.zip.transform.view"]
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
  int a[]{10, 20};
  auto z = views::zip_transform([](int x, int y) { return x + y; }, a, views::iota(5));
  static_assert(!ranges::common_range<decltype(z)>);
  int sum = 1;
  for (auto n : z) sum += n;
  return sum;
}
