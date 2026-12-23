/* cf-test
purpose = "Preserve iter_move and iter_swap on the base iterator."
clauses = ["range.as.input.iterator"]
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
  auto i = v.begin();
  auto j = v.begin();
  ++j;
  static_assert(std::is_same_v<decltype(std::ranges::iter_move(i)), int &&>);
  std::ranges::iter_swap(i, j);
  return a[0] == 22 && a[1] == 20 ? *j + std::ranges::iter_move(i) : 1;
}
