/* cf-test
purpose = "Return a reference to an element of a tuple denoted by an xvalue."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator", "range.as.rvalue.overview"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_as_rvalue = 202207 }
*/
#include <ranges>
#include <utility>
using P = std::pair<int, int>;
int main() {
  P a[]{{42, 7}};
  auto v = a | std::views::as_rvalue | std::views::keys;
  static_assert(std::same_as<decltype(*v.begin()), int&&>);
  int&& x = *v.begin();
  return &x == &a[0].first ? x : 0;
}
