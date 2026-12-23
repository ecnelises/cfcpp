/* cf-test
purpose = "Bypass the cached result during iter_move."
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
  int a[] = {21};
  auto v = a | std::views::transform([&](int x) {
             ++n;
             return x;
           }) |
           std::views::cache_latest;
  auto i = v.begin();
  int x = *i;
  int y = std::ranges::iter_move(i);
  return n == 2 ? x + y : 1;
}
