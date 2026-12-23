/* cf-test
purpose = "Stop before the first descending adjacent pair."
clauses = ["is.sorted"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {2, 40, 1};
  auto i = std::ranges::is_sorted_until(a, a + 3);
  return i == a + 2 && !std::ranges::is_sorted(a) ? i[-2] + i[-1] : 1;
}
