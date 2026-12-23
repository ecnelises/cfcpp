/* cf-test
purpose = "Deduce an input view over an array reference."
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
  std::ranges::as_input_view v(a);
  static_assert(std::is_same_v<
                decltype(v),
                std::ranges::as_input_view<std::ranges::ref_view<int[2]>>>);
  return *v.begin() + *++v.begin();
}
