/* cf-test
purpose = "Return the correct empty insertion interval for a missing key."
clauses = ["equal.range","lower.bound","binary.search"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {2, 40};
  auto r = std::ranges::equal_range(a, 5);
  auto x = std::ranges::lower_bound(a, a, 3);
  return r.empty() && r.begin() == a + 1 && x == a &&
                 !std::ranges::binary_search(a, 5)
             ? 42
             : 1;
}
