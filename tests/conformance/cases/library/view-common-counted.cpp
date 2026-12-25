/* cf-test
purpose = "A counted forward iterator can preserve size while still requiring a common iterator."
clauses = ["range.common.overview", "range.common.view"]
mode = "run"
result = 42
hosted = true
*/
#include <forward_list>
#include <ranges>
int main() {
  std::forward_list<int> a{8, 13, 21, 100};
  auto part = std::views::counted(a.begin(), 3);
  auto view = part | std::views::common;
  static_assert(std::ranges::sized_range<decltype(view)>);
  static_assert(std::ranges::common_range<decltype(view)>);
  if (view.size() != 3 || std::ranges::distance(view) != 3) return 0;
  int n = 0;
  for (int x : view) n += x;
  return n;
}
