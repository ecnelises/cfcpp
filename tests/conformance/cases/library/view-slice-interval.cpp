/* cf-test
purpose = "Slicing a sized pointer subrange preserves its iterator pair"
clauses = ["range.take.overview","range.drop.overview","range.subrange"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{8, 40, 2};
  auto v = std::ranges::subrange(a, a + 3) | std::views::drop(1) |
           std::views::take(5);
  static_assert(std::same_as<decltype(v), std::ranges::subrange<int *>>);
  return v[0] + v[1];
}
