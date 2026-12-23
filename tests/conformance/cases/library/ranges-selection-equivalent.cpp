/* cf-test
purpose = "Handle equivalent input without repeatedly selecting one equal pivot."
clauses = ["alg.nth.element"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[80];
  std::fill(a, a + 80, 42);
  std::nth_element(a, a + 39, a + 80);
  return a[39];
}
