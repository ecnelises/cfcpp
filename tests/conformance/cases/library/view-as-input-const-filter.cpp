/* cf-test
purpose = "Iterate a const filter over a non-forward input view."
clauses = ["range.as.input.view","range.filter.view"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {1, 20, 3, 22};
  const auto v = a | std::views::as_input |
                 std::views::filter([](int i) { return i % 2 == 0; });
  static_assert(std::ranges::input_range<decltype(v)>);
  int n = 0;
  for (int i : v)
    n += i;
  return n;
}
