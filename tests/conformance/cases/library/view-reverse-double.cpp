/* cf-test
purpose = "Composing two reverse closures recovers the underlying view"
clauses = ["range.reverse.overview", "range.adaptor.object"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
constexpr bool check() {
  int a[]{42, 0};
  auto both = std::views::reverse | std::views::reverse;
  auto result = a | both;
  static_assert(std::same_as<decltype(result), std::ranges::ref_view<int[2]>>);
  return result.begin() == a && result.front() == 42;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
