/* cf-test
purpose = "Detect a true element after the first false element."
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
  int a[] = {2, 40, 1, 3};
  auto pred = [](int x) { return x % 2 == 0; };
  if (!std::ranges::is_partitioned(a, pred))
    return 1;
  a[3] = 2;
  return !std::ranges::is_partitioned(a, pred) ? 42 : 2;
}
