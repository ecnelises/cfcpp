/* cf-test
purpose = "Taking and dropping adjust the count of a finite repetition"
clauses = ["range.repeat.view","range.take.overview","range.drop.overview"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  auto r =
      std::views::repeat(40, 8) | std::views::drop(3) | std::views::take(2);
  static_assert(std::same_as<decltype(r), std::ranges::repeat_view<int, int>>);
  return r.front() + r.size();
}
