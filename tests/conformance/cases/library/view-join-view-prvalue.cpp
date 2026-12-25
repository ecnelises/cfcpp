/* cf-test
purpose = "A prvalue inner view is supported in all three editions."
clauses = ["range.join.overview", "range.join.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{20, 22};
  auto v = a | std::views::transform([](int x) { return std::views::single(x); })
             | std::views::join;
  static_assert(!std::ranges::forward_range<decltype(v)>);
  int n = 0;
  for (int x : v) n += x;
  return n;
}
