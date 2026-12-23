/* cf-test
purpose = "An unbounded prefix supplies a storage estimate for a dropped suffix"
clauses = ["range.take.view","range.drop.view","range.prim.size.hint"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
int main() {
  auto v = std::views::iota(10) | std::views::take(44) | std::views::drop(2);
  return std::ranges::reserve_hint(v);
}
