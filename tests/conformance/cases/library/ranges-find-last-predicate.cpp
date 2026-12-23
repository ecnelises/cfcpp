/* cf-test
purpose = "Locate the last matching and non-matching elements separately."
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
  int a[] = {1, 40, 7, 2};
  auto even = [](int i) { return !(i % 2); };
  auto r = std::ranges::find_last_if(a, even);
  auto s = std::ranges::find_last_if_not(a, even);
  return s.begin() == a + 2 && r.begin() == a + 3 ? *r.begin() + 40 : 1;
}
