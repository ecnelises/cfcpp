/* cf-test
purpose = "Use ordinary iterator partition, partition_point and is_partitioned."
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
  int a[] = {1, 40, 2, 3, 5};
  auto pred = [](int x) { return x % 2 == 0; };
  auto r = std::partition(a, a + 5, pred);
  return r == a + 2 && std::is_partitioned(a, a + 5, pred) &&
                 std::partition_point(a, a + 5, pred) == a + 2
             ? a[0] + a[1]
             : 1;
}
