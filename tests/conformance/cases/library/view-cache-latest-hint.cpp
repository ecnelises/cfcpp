/* cf-test
purpose = "Forward an approximate length without adding an exact size."
clauses = ["range.cache.latest.view"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
struct Stop {
  int *p;
  friend bool operator==(int *x, Stop s) { return x == s.p; }
};
struct R {
  int a[2];
  int *begin() { return a; }
  Stop end() { return {a + 2}; }
  unsigned reserve_hint() const { return 42; }
};
int main() {
  R x{{20, 22}};
  auto v = x | std::views::cache_latest;
  static_assert(!std::ranges::sized_range<decltype(v)>);
  return v.reserve_hint();
}
