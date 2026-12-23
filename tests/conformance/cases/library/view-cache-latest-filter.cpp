/* cf-test
purpose = "Cache transformed values across predicate evaluation and dereference."
clauses = ["range.cache.latest.overview","range.filter.view"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
int main() {
  int n = 0;
  int a[] = {1, 20, 3, 22};
  auto v = a | std::views::transform([&](int x) {
             ++n;
             return x;
           }) |
           std::views::cache_latest |
           std::views::filter([](int i) { return i % 2 == 0; });
  int s = 0;
  for (int i : v)
    s += i;
  return n == 4 ? s : 1;
}
