/* cf-test
purpose = "A non-throwing reference result preserves mutation and the underlying legacy category."
clauses = ["range.zip.transform.iterator"]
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
  int a[]{1, 22}, b[]{18, 2};
  auto z = views::zip_transform([](int &x, int &) noexcept -> int & { return x; }, a, b);
  using I = ranges::iterator_t<decltype(z)>;
  static_assert(same_as<typename I::iterator_category, random_access_iterator_tag>);
  static_assert(noexcept(*declval<I &>()));
  *z.begin() = 20;
  return a[0] + z[1];
}
