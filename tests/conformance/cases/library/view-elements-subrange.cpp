/* cf-test
purpose = "Extract begin and end iterators from subrange objects."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{20, 22, 3};
  using R = std::ranges::subrange<int*>;
  R r[]{R(a, a+1), R(a+1, a+3)};
  auto b = r | std::views::keys;
  auto e = r | std::views::values;
  static_assert(std::same_as<decltype(*b.begin()), int*>);
  return *b[0] + *e[0];
}
