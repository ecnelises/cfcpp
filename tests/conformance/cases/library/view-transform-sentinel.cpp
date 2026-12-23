/* cf-test
purpose = "Propagate sized sentinel differences in both subtraction directions."
clauses = ["range.transform.sentinel"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {14, 7, 3};
  auto r =
      std::ranges::subrange(std::counted_iterator(a, 3), std::default_sentinel);
  auto v = r | std::views::transform([](int x) { return x * 3; });
  auto i = v.begin();
  auto e = v.end();
  return e - i == 3 && i - e == -3 ? *i : 1;
}
