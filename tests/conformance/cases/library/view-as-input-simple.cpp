/* cf-test
purpose = "Share the const iterator type for a simple view."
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
  const auto &w = v;
  static_assert(std::is_same_v<decltype(v.begin()), decltype(w.begin())>);
  auto i = w.begin();
  *i += 22;
  return a[0];
}
