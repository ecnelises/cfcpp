/* cf-test
purpose = "Produce value results from a range of integers."
clauses = ["alg.min.max"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {2, 40, 19};
  return std::ranges::min(a) + std::ranges::max(a);
}
