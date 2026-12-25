/* cf-test
purpose = "The tuple proxy preserves random access and borrowing across array-backed views."
clauses = ["range.zip.view", "range.zip.iterator", "ranges.syn"]
mode = "constexpr"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
using namespace std;
constexpr int test() {
  int a[]{20,22,88}, b[]{2,4};
  auto z = views::zip(a, b);
  static_assert(ranges::random_access_range<decltype(z)>);
  static_assert(ranges::borrowed_range<decltype(z)>);
  static_assert(ranges::common_range<decltype(z)>);
  static_assert(!ranges::contiguous_range<decltype(z)>);
  static_assert(same_as<ranges::range_reference_t<decltype(z)>,tuple<int&,int&>>);
  return int(z.size())+40;
}
static_assert(test() == 42);
int main(){return test();}
