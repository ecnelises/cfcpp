/* cf-test
purpose = "Leave positions unchanged on empty unique and unique_copy inputs."
clauses = ["alg.unique"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {42};
  auto t = std::ranges::unique(a, a);
  auto c = std::ranges::unique_copy(a, a, a);
  return t.empty() && c.in == a && c.out == a ? a[0] : 1;
}
