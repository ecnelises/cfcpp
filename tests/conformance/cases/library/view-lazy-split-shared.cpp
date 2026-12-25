/* cf-test
purpose = "Advancing the field iterator changes the current position of an input-only base."
clauses = ["range.lazy.split.overview", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.outer.value", "range.lazy.split.inner"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
#include <sstream>
int main() {
  std::istringstream input("1 20 0 22 0");
  auto v = std::views::istream<int>(input) | std::views::lazy_split(0);
  auto it = v.begin();
  auto g = *it;
  auto inner = g.begin();
  static_assert(std::same_as<decltype(inner++), void>);
  static_assert(std::same_as<decltype(it++), void>);
  ++inner;
  int n = *g.begin();
  ++it;
  n += *(*it).begin();
  ++it;
  if (it == v.end() || (*it).begin() != (*it).end()) return 1;
  return ++it == v.end() ? n : 0;
}
