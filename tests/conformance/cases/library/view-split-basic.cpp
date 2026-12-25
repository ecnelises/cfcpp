/* cf-test
purpose = "Split a forward range on an element without copying its members."
clauses = ["range.split.overview", "range.split.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{20, 0, 21};
  auto v = a | std::views::split(0);
  static_assert(std::ranges::forward_range<decltype(v)>);
  static_assert(!std::ranges::bidirectional_range<decltype(v)>);
  static_assert(!std::ranges::borrowed_range<decltype(v)>);
  auto i = v.begin();
  auto first = *i++;
  auto second = *i++;
  ++*second.begin();
  return i == v.end() && a[2] == 22 ? *first.begin() + a[2] : 0;
}
