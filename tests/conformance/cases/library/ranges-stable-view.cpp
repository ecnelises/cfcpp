/* cf-test
purpose = "Sort an interior subrange while preserving the exterior elements."
clauses = ["stable.sort"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <ranges>
int main() {
  int a[] = {1, 40, 3, 2, 5};
  auto r = std::ranges::subrange(a + 1, a + 4);
  auto i = std::ranges::stable_sort(r);
  return i == a + 4 && a[0] == 1 && a[4] == 5 ? a[1] + a[3] : 1;
}
