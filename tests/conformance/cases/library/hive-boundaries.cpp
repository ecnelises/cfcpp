/* cf-test
purpose = "Iterate in both directions across sparse groups and compare positions across blocks."
clauses = ["hive.overview", "hive.modifiers", "hive.operations", "hive.capacity"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hive>
#include <ranges>
using namespace std;
using H = hive<int>;
static_assert(H::is_within_hard_limits(hive_limits(2, 65)));
static_assert(ranges::bidirectional_range<H> &&
              ranges::bidirectional_range<const H>);
static_assert(
    three_way_comparable_with<H::iterator, H::const_iterator, strong_ordering>);
int main() {
  H h(hive_limits{65, 65});
  h.reserve(130);
  for (int i = 0; i < 130; ++i)
    h.insert(i);
  auto p = next(h.begin(), 64);
  auto a = next(h.begin(), 65);
  auto b = next(h.begin(), 129);
  if (h.get_iterator(&*a) != a || h.get_iterator(&*b) != b || p >= a ||
      b <= a || b >= h.end())
    return 2;
  h.erase(h.begin(), p);
  h.erase(a, b);
  if (next(p) != b || prev(b) != p || h.size() != 2 || *p != 64 || *b != 129)
    return 3;
  h.erase(p);
  if (*h.begin() != 129 || *h.rbegin() != 129)
    return 4;
  h.trim_capacity();
  return h.capacity() == 65 ? 42 : 1;
}
