/* cf-test
purpose = "Mutate the cached value independently of the source element."
clauses = ["range.cache.latest.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {20};
  auto v = a | std::views::transform([](int i) { return i; }) |
           std::views::cache_latest;
  auto i = v.begin();
  static_assert(std::is_same_v<decltype(*i), int &>);
  *i += 22;
  return a[0] == 20 ? *i : 1;
}
