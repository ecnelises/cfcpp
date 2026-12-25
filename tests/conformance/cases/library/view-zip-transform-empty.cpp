/* cf-test
purpose = "Zero-input projections are type-checked and decayed without invoking the function."
clauses = ["range.zip.transform.overview", "range.adjacent.transform.overview"]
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
  int calls = 0;
  int a[]{1, 2};
  auto f = [&]() -> int & { return ++calls; };
  auto z = views::zip_transform(f);
  auto w = a | views::adjacent_transform<0>(f);
  static_assert(same_as<decltype(z), ranges::empty_view<int>>);
  static_assert(same_as<decltype(w), decltype(z)>);
  return calls == 0 && z.empty() && w.empty() ? 42 : 0;
}
