/* cf-test
purpose = "Find the first violated ordering and heap relationship."
clauses = ["is.heap","is.sorted"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {2, 40, 40, 3};
  int b[] = {40, 2, 6, 4};
  return std::ranges::is_sorted_until(a) == a + 3 &&
                 std::ranges::is_heap_until(b) == b + 3
             ? a[0] + b[0]
             : 1;
}
