/* cf-test
purpose = "Compute only the first access to each position."
clauses = ["range.cache.latest.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
int main() {
  int n = 0;
  int a[] = {20, 22};
  auto v = a | std::views::transform([&](int x) {
             ++n;
             return x;
           }) |
           std::views::cache_latest;
  auto i = v.begin();
  if (n)
    return 1;
  int x = *i;
  if (*i != 20 || n != 1)
    return 2;
  ++i;
  int y = *i;
  return n == 2 && *i == 22 ? x + y : 3;
}
