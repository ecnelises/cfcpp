/* cf-test
purpose = "Find matching and non-matching positions using one predicate."
clauses = ["alg.find","alg.count"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {40, 2, 9, 5};
  auto even = [](int i) { return !(i % 2); };
  return std::ranges::find_if(a, even) == a &&
                 std::ranges::find_if_not(a, even) == a + 2
             ? 40 + std::ranges::count_if(a, even)
             : 1;
}
