/* cf-test
purpose = "Return input and output positions for partition_copy."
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
  auto [i, y, n] =
      std::ranges::partition_copy(a, b, c, [](int x) { return !(x % 2); });
  return i == a + 5 && y == b + 2 && n == c + 3 && c[2] == 5 ? b[0] + b[1] : 1;
}
