/* cf-test
purpose = "Separate elements and find the first element of the second group."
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
  auto r = std::ranges::partition(a, pred);
  return r.begin() == a + 2 && r.end() == a + 5 &&
                 std::ranges::is_partitioned(a, pred) &&
                 std::ranges::partition_point(a, pred) == a + 2
             ? a[0] + a[1]
             : 1;
}
