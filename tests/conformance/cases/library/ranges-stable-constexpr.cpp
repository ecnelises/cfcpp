/* cf-test
purpose = "Combine in-place merging and stable sorting in constant evaluation."
clauses = ["alg.merge","stable.sort"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
constexpr int f() {
  int a[] = {2, 40, 1, 30, 99};
  std::ranges::inplace_merge(a, a + 2);
  if (!std::ranges::is_sorted(a))
    return 1;
  std::stable_sort(a, a + 5, std::greater<>());
  return a[1] + a[3];
}
static_assert(f() == 42);
int main() { return f(); }
