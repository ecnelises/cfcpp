/* cf-test
purpose = "Preserve constant evaluation of const access, size and reserve hint."
clauses = ["range.as.input.view"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
constexpr int test() {
  int a[] = {20, 22};
  const auto v = a | std::views::as_input;
  static_assert(std::ranges::sized_range<decltype(v)>);
  return v.size() == 2 && v.reserve_hint() == 2 ? *v.begin() + *++v.begin() : 1;
}
static_assert(test() == 42);
int main() { return test(); }
