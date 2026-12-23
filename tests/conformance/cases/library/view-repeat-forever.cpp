/* cf-test
purpose = "Taking an infinite repetition produces a finite view with a signed bound"
clauses = ["range.repeat.view","range.take.overview","range.drop.overview"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  auto v = std::views::repeat(40) | std::views::drop(123);
  auto u = v | std::views::take(2);
  static_assert(
      std::same_as<decltype(u), std::ranges::repeat_view<int, std::ptrdiff_t>>);
  return u.size() + u[1];
}
