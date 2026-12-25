/* cf-test
purpose = "A common iterator pair allows a legacy algorithm to read and write through a distinct-sentinel range."
clauses = ["range.common.overview", "range.common.view"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <ranges>
struct End {
  int* stop;
  friend constexpr bool operator==(int* p, End e) { return p == e.stop; }
};
using V = std::ranges::subrange<int*, End>;
int main() {
  int a[]{12, 30, 3};
  auto view = V(a, End{a + 3}) | std::views::common;
  auto p = std::find(view.begin(), view.end(), 3);
  if (p == view.end()) return 0;
  *p = 30;
  std::ranges::iter_swap(view.begin(), p);
  return a[0] + a[2];
}
