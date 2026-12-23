/* cf-test
purpose = "Present a cached xvalue as a mutable lvalue."
clauses = ["range.cache.latest.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {1, 2};
  auto v = a | std::views::as_rvalue | std::views::cache_latest;
  auto i = v.begin();
  static_assert(std::is_same_v<decltype(*i), int &>);
  *i = 42;
  return a[0];
}
