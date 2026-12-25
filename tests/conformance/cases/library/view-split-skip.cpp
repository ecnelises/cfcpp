/* cf-test
purpose = "The C++20 outer iterator skips unread elements of a field on an input stream."
clauses = ["range.split.overview", "range.split.view", "range.split.outer", "range.split.outer.value", "range.split.inner"]
mode = "run"
result = 42
hosted = true
years = [20]
*/
#include <ranges>
#include <sstream>
int main() {
  std::istringstream input("20 3 4 0 22");
  auto v = std::views::istream<int>(input) | std::views::split(0);
  static_assert(!std::ranges::forward_range<decltype(v)>);
  auto i = v.begin();
  int n = *(*i).begin();
  ++i;
  return n + *(*i).begin();
}
