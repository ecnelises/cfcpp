/* cf-test
purpose = "Cache a reference without calling the deleted address-of operator."
clauses = ["range.cache.latest.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
struct Hidden {
  int x;
  Hidden *operator&() = delete;
};
int main() {
  Hidden a[] = {{42}};
  auto v = a | std::views::cache_latest;
  auto i = v.begin();
  return (*i).x;
}
