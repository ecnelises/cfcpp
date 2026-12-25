/* cf-test
purpose = "Skip the unread suffix of a partially consumed stream field."
clauses = ["range.lazy.split.overview", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.outer.value", "range.lazy.split.inner"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
#include <sstream>
int main() {
  std::istringstream input("20 3 4 0 22");
  auto v = std::views::istream<int>(input) | std::views::lazy_split(0);
  static_assert(!std::ranges::forward_range<decltype(v)>);
  auto i = v.begin();
  int n = *(*i).begin();
  ++i;
  return n + *(*i).begin();
}
