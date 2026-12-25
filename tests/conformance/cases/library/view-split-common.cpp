/* cf-test
purpose = "A split iterator at the final delimiter is distinct from the physical end."
clauses = ["range.split.overview", "range.split.view", "range.split.iterator"]
mode = "constexpr"
years = [23, 26]
*/
#include <ranges>
constexpr int f() {
  int a[]{20, 0, 22, 0};
  auto v = a | std::views::split(0);
  auto i = v.begin();
  int n = (*i++).front();
  n += (*i++).front();
  if (i == v.end() || i.base() != v.end().base() || !(*i).empty()) return 1;
  return ++i == v.end() ? n : 0;
}
static_assert(f() == 42);
