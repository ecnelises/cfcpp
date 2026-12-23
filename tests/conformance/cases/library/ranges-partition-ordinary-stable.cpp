/* cf-test
purpose = "Perform a stable split of integers through an iterator pair."
clauses = ["alg.partitions"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {1, 40, 3, 2, 5};
  auto r = std::stable_partition(a, a + 5, [](int x) { return !(x % 2); });
  return r == a + 2 && a[0] == 40 && a[2] == 1 && a[3] == 3 ? a[0] + a[1] : 1;
}
