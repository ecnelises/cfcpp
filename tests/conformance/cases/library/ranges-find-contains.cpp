/* cf-test
purpose = "Report a missing value using an empty suffix and false membership."
clauses = ["alg.find.last","alg.contains"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {40, 2};
  auto r = std::ranges::find_last(a, 0);
  return r.empty() && r.begin() == a + 2 && std::ranges::contains(a, 40) &&
                 !std::ranges::contains(a, 5)
             ? 42
             : 1;
}
