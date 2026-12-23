/* cf-test
purpose = "Accept custom ordering on the ordinary binary-search overloads."
clauses = ["alg.binary.search"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {50, 40, 40, 2};
  auto [x, y] = std::equal_range(a, a + 4, 40, std::greater<>{});
  return x == std::lower_bound(a, a + 4, 40, std::greater<>{}) &&
                 y == std::upper_bound(a, a + 4, 40, std::greater<>{}) &&
                 std::binary_search(a, a + 4, 2, std::greater<>{})
             ? *x + 2
             : 1;
}
