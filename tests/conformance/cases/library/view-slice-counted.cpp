/* cf-test
purpose = "A contiguous iterator and a count produce a span"
clauses = ["range.counted"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{1, 40, 2};
  auto v = std::views::counted(a + 1, 2);
  static_assert(std::same_as<decltype(v), std::span<int>>);
  return v.front() + v.size();
}
