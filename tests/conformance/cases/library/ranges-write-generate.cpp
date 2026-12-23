/* cf-test
purpose = "Observe generator state and a negative count without extra calls."
clauses = ["alg.generate"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[3] = {};
  int k = 19;
  auto p = std::ranges::generate(a, [&] { return ++k; });
  auto i = std::ranges::generate_n(a, -1, [&] { return ++k; });
  return p == a + 3 && i == a && k == 22 ? a[0] + a[2] : 1;
}
