/* cf-test
purpose = "Only borrow result positions from persistent ranges."
clauses = ["alg.merge"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <vector>
int main() {
  int a[] = {40};
  int b[2];
  auto r = std::ranges::merge(a, std::vector<int>{2}, b);
  static_assert(std::is_same_v<decltype(r.in2), std::ranges::dangling>);
  return r.in1 == a + 1 && b[0] == 2 ? b[0] + b[1] : 1;
}
