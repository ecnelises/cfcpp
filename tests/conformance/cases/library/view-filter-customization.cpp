/* cf-test
purpose = "Forward iterator movement and swapping to the selected base positions."
clauses = ["range.filter.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {2, 3, 42};
  auto v = a | std::views::filter([](int x) { return x % 2 == 0; });
  auto i = v.begin();
  auto j = i;
  ++j;
  std::ranges::iter_swap(i, j);
  static_assert(std::is_same_v<decltype(std::ranges::iter_move(i)), int &&>);
  return a[0];
}
