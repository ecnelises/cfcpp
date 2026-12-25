/* cf-test
purpose = "The original lazy split permits const iteration for a simple forward base."
clauses = ["range.split.overview", "range.split.view"]
mode = "run"
result = 42
hosted = true
[cxx20]
result = 20
*/
#include <ranges>
int main() {
  int a[]{1, 0, 2};
  const auto v = a | std::views::split(0);
  return std::ranges::range<decltype(v)> ? 20 : 42;
}
