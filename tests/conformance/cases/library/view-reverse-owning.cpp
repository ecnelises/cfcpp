/* cf-test
purpose = "Reversing a moved range twice preserves move-only ownership"
clauses = ["range.reverse.overview", "range.reverse.view", "range.owning.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
#include <vector>
int main() {
  auto v = std::views::reverse(std::vector<int>{41, 1});
  static_assert(!std::ranges::borrowed_range<decltype(v)>);
  auto restored = std::views::reverse(std::move(v));
  static_assert(std::same_as<decltype(restored), std::ranges::owning_view<std::vector<int>>>);
  return restored.front() + restored.back();
}
