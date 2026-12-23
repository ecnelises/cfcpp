/* cf-test
purpose = "Delegate iter_swap and iter_move to the two base iterators."
clauses = ["range.cache.latest.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {20, 22};
  auto v = a | std::views::cache_latest;
  auto w = a | std::views::cache_latest;
  auto i = v.begin();
  auto j = w.begin();
  ++j;
  std::ranges::iter_swap(i, j);
  return a[0] == 22 && a[1] == 20 ? *j + std::ranges::iter_move(i) : 1;
}
