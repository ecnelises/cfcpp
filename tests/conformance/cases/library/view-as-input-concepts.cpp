/* cf-test
purpose = "Reduce a borrowed contiguous range to a non-common single-pass view."
clauses = ["range.as.input.view"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {20, 22};
  auto v = a | std::views::as_input;
  static_assert(std::ranges::input_range<decltype(v)>);
  static_assert(!std::ranges::common_range<decltype(v)>);
  static_assert(!std::ranges::forward_range<decltype(v)>);
  static_assert(std::ranges::borrowed_range<decltype(v)>);
  int n = 0;
  for (int i : v)
    n += i;
  return n;
}
