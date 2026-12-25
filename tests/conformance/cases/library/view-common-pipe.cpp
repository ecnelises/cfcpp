/* cf-test
purpose = "A composed closure converts sentinel-based views and keeps the result usable with a second adaptor."
clauses = ["range.common.overview", "range.common.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{9, 20, 22, 99};
  auto pipeline = std::views::take_while([](int x) { return x != 99; }) |
                  std::views::common | std::views::drop(1);
  auto view = a | pipeline;
  static_assert(std::ranges::common_range<decltype(view)>);
  int result = 0;
  for (int x : view) result += x;
  return result;
}
