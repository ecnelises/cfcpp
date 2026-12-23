/* cf-test
purpose = "A bounded iota remains an iota view through two adaptors"
clauses = ["range.take.overview","range.drop.overview","range.iota.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  auto v = std::views::iota(10, 30) | std::views::drop(3) | std::views::take(3);
  static_assert(std::same_as<decltype(v), std::ranges::iota_view<int, int>>);
  int s = 0;
  for (int x : v)
    s += x;
  return s;
}
