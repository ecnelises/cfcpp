/* cf-test
purpose = "Joined references modify the original row and preserve iter_move."
clauses = ["range.join.overview", "range.join.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[][2]{{1, 2}, {3, 4}};
  auto v = std::views::join(a);
  using I = decltype(v.begin());
  static_assert(std::same_as<std::iter_reference_t<I>, int &>);
  static_assert(std::same_as<std::iter_rvalue_reference_t<I>, int &&>);
  auto i = v.begin(), j = v.end();
  --j;
  std::ranges::iter_swap(i, j);
  int x = std::ranges::iter_move(i);
  *j = 38;
  return x + a[1][1];
}
