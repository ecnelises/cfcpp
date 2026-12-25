/* cf-test
purpose = "Deduce a zip transform view and convert between its mutable and const iterators."
clauses = ["range.zip.transform.view", "range.zip.transform.iterator"]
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
  auto z = ranges::zip_transform_view([](int x) { return x * 2; }, a);
  auto it = z.begin();
  decltype(as_const(z).begin()) second = it;
  return *second + 2;
}
