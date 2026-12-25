/* cf-test
purpose = "A three-element projection can refer to the middle element of each window."
clauses = ["range.adjacent.transform.iterator", "range.adjacent.transform.overview"]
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
  int a[]{5, 10, 12, 20};
  auto z = views::adjacent_transform<3>(a, [](int, int &x, int) -> int & { return x; });
  static_assert(same_as<ranges::range_reference_t<decltype(z)>, int &>);
  z[0] = 30;
  return a[1] + z[1];
}
