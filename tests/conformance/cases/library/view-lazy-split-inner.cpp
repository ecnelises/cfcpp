/* cf-test
purpose = "Expose the underlying iterator, forward traversal and indirect move and swap operations."
clauses = ["range.lazy.split.overview", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.outer.value", "range.lazy.split.inner"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{20, 21, 0};
  const auto v = a | std::views::lazy_split(0);
  auto g = *v.begin();
  static_assert(std::ranges::forward_range<decltype(g)>);
  static_assert(!std::ranges::common_range<decltype(g)>);
  auto i = g.begin();
  auto j = i++;
  static_assert(std::same_as<decltype(std::ranges::iter_move(i)), int&&>);
  if (i.base() != a+1 || j.base() != a || i == j) return 1;
  ++*i;
  std::ranges::iter_swap(i, j);
  return a[0] == 22 ? *j + std::ranges::iter_move(i) : 0;
}
