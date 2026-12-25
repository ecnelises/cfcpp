/* cf-test
purpose = "Propagate borrowing through elements_view from C++23."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator"]
mode = "run"
result = 42
hosted = true
[cxx20]
result = 20
*/
#include <ranges>
#include <utility>
using P = std::pair<int, int>;
int main() {
  P a[]{{42, 0}};
  auto v = a | std::views::keys;
  constexpr bool borrowed = std::ranges::borrowed_range<decltype(v)>;
  return borrowed ? v.front() : 20;
}
