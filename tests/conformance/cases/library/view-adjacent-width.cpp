/* cf-test
purpose = "Sizes saturate at zero for short ranges. Width zero uses the empty-view adaptor case."
clauses = ["range.adjacent.view", "range.adjacent.overview"]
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
  int a[]{5, 10};
  auto wide = views::adjacent<3>(a);
  auto exact = a | views::adjacent<2>;
  auto single = views::adjacent<1>(a);
  auto none = a | views::adjacent<0>;
  static_assert(same_as<decltype(none), ranges::empty_view<tuple<>>>);
  return wide.begin() == wide.end() && wide.size() == 0 && exact.size() == 1 &&
         single.size() == 2 && none.empty() ? 42 : 0;
}
