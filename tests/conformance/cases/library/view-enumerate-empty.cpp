/* cf-test
purpose = "An empty sized common base starts and ends at index zero."
clauses = ["range.enumerate.overview", "range.enumerate.view", "range.enumerate.iterator"]
mode = "constexpr"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_enumerate = 202302 }
*/
#include <ranges>
constexpr bool check() {
  auto v = std::views::empty<int> | std::views::enumerate;
  return v.empty() && v.size() == 0 && v.end().index() == 0 && v.begin() == v.end();
}
static_assert(check());
