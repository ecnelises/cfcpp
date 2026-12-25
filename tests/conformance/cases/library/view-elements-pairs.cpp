/* cf-test
purpose = "Project keys and values by reference through a pipe and a direct adaptor call."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <utility>
using P = std::pair<int, int>;
int main() {
  P a[]{{7, 10}, {20, 4}};
  auto k = a | std::views::keys;
  auto v = std::views::values(a);
  static_assert(std::same_as<std::ranges::range_reference_t<decltype(k)>, int&>);
  k[1] += 12;
  v.front() += a[1].first;
  return a[0].second;
}
