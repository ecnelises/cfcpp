/* cf-test
purpose = "Stop a filtered non-common input at its distinct sentinel."
clauses = ["range.filter.sentinel"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {1, 20, 3, 22};
  auto r =
      std::ranges::subrange(std::counted_iterator(a, 4), std::default_sentinel);
  auto v = r | std::views::filter([](int x) { return x % 2 == 0; });
  int n = 0;
  for (int x : v)
    n += x;
  return n;
}
