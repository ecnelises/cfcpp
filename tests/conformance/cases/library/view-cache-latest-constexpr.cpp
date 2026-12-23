/* cf-test
purpose = "Support constant evaluation with size and reserve hint."
clauses = ["range.cache.latest.view"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
constexpr int test() {
  int a[] = {20, 22};
  auto v = a | std::views::cache_latest;
  const auto &c = v;
  auto i = v.begin();
  int n = *i;
  i++;
  return c.size() == 2 && c.reserve_hint() == 2 ? n + *i : 1;
}
static_assert(test() == 42);
int main() { return test(); }
