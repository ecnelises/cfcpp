/* cf-test
purpose = "Locate overlapping final matches and related iterator positions."
clauses = ["alg.find.end","alg.find.first.of","alg.adjacent.find"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <compare>
int main() {
  int a[] = {2, 40, 2, 40, 2};
  int b[] = {2, 40, 2};
  return std::find_end(a, a + 5, b, b + 3) == a + 2 &&
                 std::find_first_of(a, a + 5, b + 1, b + 2) == a + 1 &&
                 std::adjacent_find(a, a + 5) == a + 5
             ? 42
             : 1;
}
