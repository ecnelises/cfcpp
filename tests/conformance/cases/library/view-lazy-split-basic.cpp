/* cf-test
purpose = "Split a forward range on an element without copying its members."
clauses = ["range.lazy.split.overview", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.outer.value", "range.lazy.split.inner"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{20, 0, 21};
  auto v = a | std::views::lazy_split(0);
  static_assert(std::ranges::forward_range<decltype(v)>);
  static_assert(!std::ranges::bidirectional_range<decltype(v)>);
  static_assert(!std::ranges::borrowed_range<decltype(v)>);
  auto i = v.begin();
  auto first = *i++;
  auto second = *i++;
  ++*second.begin();
  return i == v.end() && a[2] == 22 ? *first.begin() + a[2] : 0;
}
