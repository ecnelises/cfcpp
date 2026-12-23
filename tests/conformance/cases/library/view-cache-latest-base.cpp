/* cf-test
purpose = "Recover the underlying iterator, sentinel and view."
clauses = ["range.cache.latest.sentinel","range.cache.latest.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {20, 22};
  std::ranges::cache_latest_view v(a);
  auto i = v.begin();
  auto e = v.end();
  static_assert(std::is_same_v<decltype(i.base()), int *const &>);
  static_assert(noexcept(i.base()));
  auto p = std::move(i).base();
  return p == a && e.base() == a + 2 && v.base().begin() == a &&
                 std::move(v).base().end() == a + 2
             ? 42
             : 1;
}
