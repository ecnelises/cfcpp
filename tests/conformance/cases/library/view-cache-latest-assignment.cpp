/* cf-test
purpose = "Reset the destination cache when copying a new source."
clauses = ["range.cache.latest.view"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
struct Op {
  int *calls;
  int operator()(int x) const {
    ++*calls;
    return x;
  }
};
int main() {
  int n = 0;
  int a[] = {20};
  int b[] = {22};
  auto v = a | std::views::transform(Op{&n}) | std::views::cache_latest;
  auto w = b | std::views::transform(Op{&n}) | std::views::cache_latest;
  int x = *v.begin();
  int y = *w.begin();
  v = w;
  int z = *v.begin();
  return n == 3 && y == z ? x + z : 1;
}
