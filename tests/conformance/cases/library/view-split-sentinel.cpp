/* cf-test
purpose = "Do not terminate at a non-common sentinel while a trailing empty field is pending."
clauses = ["range.split.overview", "range.split.view", "range.split.sentinel", "range.split.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
struct Stop {
  int *p;
  friend bool operator==(int *i, Stop s) { return i == s.p; }
};
int main() {
  int a[]{40, 0};
  auto r = std::ranges::subrange(a, Stop{a+2});
  auto v = r | std::views::split(0);
  static_assert(!std::ranges::common_range<decltype(v)>);
  auto i = v.begin();
  if (i.base() != a || (*i).size() != 1) return 1;
  int x = (*i).front();
  ++i;
  if (i == v.end() || i.base() != a+2 || !(*i).empty()) return 2;
  return ++i == v.end() ? x + 2 : 0;
}
