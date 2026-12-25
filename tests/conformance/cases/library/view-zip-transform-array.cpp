/* cf-test
purpose = "Propagate random access through a projection returning values and use the input legacy category."
clauses = ["range.zip.transform.view", "range.zip.transform.iterator", "range.zip.transform.overview"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
#include <utility>
using namespace std;
constexpr int test() {
  int a[]{10, 20}, b[]{5, 7, 99};
  auto z = views::zip_transform([](int x, int y) { return x + y; }, a, b);
  static_assert(ranges::random_access_range<decltype(z)>);
  static_assert(ranges::sized_range<decltype(z)>);
  static_assert(!ranges::borrowed_range<decltype(z)>);
  static_assert(same_as<ranges::range_reference_t<decltype(z)>, int>);
  static_assert(same_as<ranges::iterator_t<decltype(z)>::iterator_category,
                        input_iterator_tag>);
  return z.size() == 2 && z.end() - z.begin() == 2 ? z.front() + z[1] : 0;
}
static_assert(test() == 42);
int main() { return test(); }
