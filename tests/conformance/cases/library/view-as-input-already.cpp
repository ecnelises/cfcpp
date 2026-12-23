/* cf-test
purpose = "Keep the same type for a non-common single-pass view."
clauses = ["range.as.input.overview"]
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
  auto w = v | std::views::as_input;
  static_assert(std::is_same_v<decltype(w), decltype(v)>);
  return *w.begin() + *++w.begin();
}
