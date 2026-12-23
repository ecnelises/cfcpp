/* cf-test
purpose = "An optional view remains an optional after taking or dropping"
clauses = ["range.take.overview","range.drop.overview"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
int main() {
  std::optional<int> a{42};
  auto v = a | std::views::take(8);
  auto w = a | std::views::drop(1);
  static_assert(std::is_same_v<decltype(v), std::optional<int>>);
  return w ? 0 : *v;
}
