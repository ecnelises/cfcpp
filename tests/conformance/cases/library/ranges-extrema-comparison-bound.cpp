/* cf-test
purpose = "Find both extrema within the specified pairwise comparison limit."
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
  int a[] = {40, 2, 2, 3, 40, 7};
  int n = 0;
  auto r = std::ranges::minmax_element(a, [&](int x, int y) {
    ++n;
    return x < y;
  });
  return n <= 7 ? *r.min + *r.max : 1;
}
