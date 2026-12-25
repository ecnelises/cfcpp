/* cf-test
purpose = "A forward field's inner iterator can move out its current base position."
clauses = ["range.lazy.split.overview", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.inner"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{4, 42, 0, 1};
  std::ranges::lazy_split_view v(a, 0);
  auto g = *v.begin();
  auto i = g.begin();
  ++i;
  static_assert(std::same_as<decltype(std::move(i).base()), int*>);
  return *std::move(i).base();
}
