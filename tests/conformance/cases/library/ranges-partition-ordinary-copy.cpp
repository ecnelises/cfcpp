/* cf-test
purpose = "Return both output positions for ordinary partition_copy."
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
  int b[2], c[3];
  auto [y, n] =
      std::partition_copy(a, a + 5, b, c, [](int x) { return !(x % 2); });
  return y == b + 2 && n == c + 3 && c[2] == 5 ? b[0] + b[1] : 1;
}
