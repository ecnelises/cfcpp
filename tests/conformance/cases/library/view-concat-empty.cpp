/* cf-test
purpose = "An arbitrary sequence of empty bases immediately reaches the end."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "constexpr"
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
constexpr bool f() {
  auto e = std::views::empty<int>;
  auto v = std::views::concat(e, e, e);
  return v.size() == 0 && v.begin() == v.end() && v.end() - v.begin() == 0;
}
static_assert(f());
