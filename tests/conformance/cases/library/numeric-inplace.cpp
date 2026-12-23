/* cf-test
purpose = "Invert adjacent differences and take exclusive product prefixes in place."
clauses = ["adjacent.difference","partial.sum","exclusive.scan"]
mode = "run"
result = 42
hosted = true
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
int main() {
  int a[] = {1, 2, 3, 4};
  int out[4] = {};
  auto r = std::adjacent_difference(a, a + 4, out);
  if (r != out + 4 || out[0] != 1 || out[3] != 1)
    return 1;
  std::partial_sum(out, out + 4, out, std::plus<>{});
  std::exclusive_scan(out, out + 4, out, 7, std::multiplies<>{});
  return out[0] == 7 && out[1] == 7 && out[2] == 14 ? out[3] : 2;
}
