/* cf-test
purpose = "No field is produced by an empty base."
clauses = ["range.split.overview", "range.split.view"]
mode = "constexpr"
*/
#include <ranges>
constexpr auto input = std::views::empty<int>;
constexpr bool f() {
  auto v = input | std::views::split(1);
  return v.begin() == v.end();
}
static_assert(f());
