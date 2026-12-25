/* cf-test
purpose = "The deduction guide wraps lvalue ranges with views::all."
clauses = ["range.zip.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
using namespace std;
constexpr int test() {
  int a[]{20,22,88}, b[]{2,4};
  auto z = views::zip(a, b);
  auto z1 = ranges::zip_view(a,b);
  static_assert(same_as<decltype(z1),decltype(z)>);
  return int(ranges::distance(z1)) + 40;
}
static_assert(test() == 42);
int main(){return test();}
