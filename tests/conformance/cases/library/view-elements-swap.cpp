/* cf-test
purpose = "Indirect operations target only the projected member."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <utility>
using P = std::pair<int, int>;
int main() {
  P a[]{{7, 20}, {8, 22}};
  auto v = a | std::views::values;
  auto i = v.begin();
  static_assert(std::same_as<decltype(std::ranges::iter_move(i)), int&&>);
  std::ranges::iter_swap(i, i + 1);
  if (a[0].first != 7 || a[1].first != 8 || a[0].second != 22) return 1;
  return a[1].second + std::ranges::iter_move(i);
}
