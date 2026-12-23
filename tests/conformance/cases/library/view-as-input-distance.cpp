/* cf-test
purpose = "Keep the underlying sentinel and both directions of sized subtraction."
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
  auto v = std::views::as_input(a);
  auto i = v.begin();
  auto e = v.end();
  static_assert(std::is_same_v<decltype(e), int *>);
  static_assert(std::sized_sentinel_for<decltype(e), decltype(i)>);
  return e - i == 2 && i - e == -2 && i != e && e != i && ++i != e && ++i == e
             ? 42
             : 1;
}
