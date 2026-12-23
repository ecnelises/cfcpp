/* cf-test
purpose = "Check a contained sequence and an empty pattern."
clauses = ["alg.contains"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {1, 2, 40, 5};
  int b[] = {2, 40};
  return std::ranges::contains_subrange(a, b) &&
                 std::ranges::contains_subrange(a, a + 4, b, b) &&
                 !std::ranges::contains_subrange(b, a)
             ? 42
             : 1;
}
