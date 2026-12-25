/* cf-test
purpose = "Assign through the prvalue reference tuple returned by dereference."
clauses = ["range.zip.iterator", "range.zip.overview"]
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
  auto it = z.begin(); *it = tuple(40,2);
  return a[0] + b[0];
}
static_assert(test() == 42);
int main(){return test();}
