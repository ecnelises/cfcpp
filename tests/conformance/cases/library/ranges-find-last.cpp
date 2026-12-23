/* cf-test
purpose = "Select the final match and the following suffix."
clauses = ["alg.find.last"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {40, 2, 40, 5};
  auto r = std::ranges::find_last(a, 40);
  return r.begin() == a + 2 && r.end() == a + 4 ? *r.begin() + r.size() : 1;
}
