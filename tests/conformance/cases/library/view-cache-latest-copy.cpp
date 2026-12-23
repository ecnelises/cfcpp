/* cf-test
purpose = "Do not copy the cached object into a new view."
clauses = ["range.cache.latest.view"]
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
  auto w = v;
  int y = *w.begin();
  return n == 2 ? x + y : 1;
}
