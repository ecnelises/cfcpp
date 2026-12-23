/* cf-test
purpose = "An iterator pair can be initialized by the subrange conversion operator"
clauses = ["pairs.pair","range.subrange"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <utility>
#include <compare>
#include <concepts>
#include <ranges>
int main() {
  int a[]{42, 0};
  std::ranges::subrange v(a, a + 2);
  std::pair<int *, int *> p = v;
  return *p.first;
}
