/* cf-test
purpose = "Retain order and ownership when partitioning move-only elements."
clauses = ["alg.partitions"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <memory>
int main() {
  std::unique_ptr<int> a[4];
  a[1] = std::make_unique<int>(40);
  a[3] = std::make_unique<int>(2);
  auto r =
      std::ranges::stable_partition(a, [](const auto &x) { return bool(x); });
  return r.size() == 2 && !a[2] && !a[3] ? *a[0] + *a[1] : 1;
}
