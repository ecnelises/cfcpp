/* cf-test
purpose = "A projection callable only through a mutable reference disables const iteration."
clauses = ["range.zip.transform.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
#include <utility>
using namespace std;
struct Plus {
  int operator()(int x, int y) { return x + y; }
};
int main() {
  int a[]{20, 22};
  auto z = views::zip_transform(Plus{}, a, a);
  static_assert(!ranges::range<const decltype(z)>);
  return z.front() + 2;
}
