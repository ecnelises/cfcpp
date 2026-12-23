/* cf-test
purpose = "Return the first member of an equal adjacent pair."
clauses = ["alg.adjacent.find"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {2, 40, 40};
  auto r = std::ranges::adjacent_find(a);
  auto e = std::ranges::adjacent_find(a, a + 1);
  return e == a + 1 && r == a + 1 ? *r + 2 : 1;
}
