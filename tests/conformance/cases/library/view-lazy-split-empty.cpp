/* cf-test
purpose = "No field is produced by an empty base."
clauses = ["range.lazy.split.overview", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.outer.value", "range.lazy.split.inner"]
mode = "constexpr"
years = [23, 26]
*/
#include <ranges>
constexpr auto input = std::views::empty<int>;
constexpr bool f() {
  auto v = input | std::views::lazy_split(1);
  return v.begin() == v.end();
}
static_assert(f());
