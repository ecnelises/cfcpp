/* cf-test
purpose = "The drop sentinel and iterator refer directly to the underlying range, while the take sentinel depends on the predicate box."
clauses = ["range.take.while.overview", "range.drop.while.overview"]
mode = "run"
result = 23
hosted = true
[cxx20]
result = 20
*/
#include <ranges>
int main() {
  int numbers[]{1, 42};
  auto small = [](int n) { return n < 10; };
  auto a = numbers | std::views::take_while(small);
  auto b = numbers | std::views::drop_while(small);
  static_assert(!std::ranges::borrowed_range<decltype(a)>);
  return std::ranges::borrowed_range<decltype(b)> ? 23 : 20;
}
