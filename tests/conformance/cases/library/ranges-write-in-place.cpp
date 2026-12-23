/* cf-test
purpose = "Use the first input as the destination of a binary transformation."
clauses = ["alg.transform"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {20, 1}, b[] = {20, 1};
  auto r = std::ranges::transform(a, a + 2, b, b + 2, a, std::plus<>{});
  return r.out == a + 2 ? a[0] + a[1] : 1;
}
