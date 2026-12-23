/* cf-test
purpose = "Find a run of equivalent values including a zero request."
clauses = ["alg.search"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {2, 40, 40, 3};
  auto r = std::ranges::search_n(a, 2, 40);
  auto q = std::ranges::search_n(a, 0, 2);
  return q.empty() && q.begin() == a && r.begin() == a + 1 && r.end() == a + 3
             ? r[0] + 2
             : 1;
}
