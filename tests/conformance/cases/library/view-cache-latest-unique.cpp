/* cf-test
purpose = "Own a move-only transformed element until the next increment."
clauses = ["range.cache.latest.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
#include <memory>
int main() {
  int a[] = {20, 22};
  auto v =
      a |
      std::views::transform([](int x) { return std::make_unique<int>(x); }) |
      std::views::cache_latest;
  auto i = v.begin();
  int x = **i;
  ++i;
  return x + **i;
}
