/* cf-test
purpose = "Deduce a single-element pattern and retain references within a contiguous field."
clauses = ["range.split.overview", "range.split.view", "range.split.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{1, 20, 22, 0, 7};
  std::ranges::split_view v(a, 0);
  auto g = *v.begin();
  static_assert(std::ranges::contiguous_range<decltype(g)>);
  return g.data() == a && g.size() == 3 ? g[1] + g[2] : 0;
}
