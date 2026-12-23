/* cf-test
purpose = "Store exactly one element from each contiguous run."
clauses = ["alg.unique"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {40, 40, 2, 40};
  int b[3];
  auto r = std::ranges::unique_copy(a, b);
  return r.in == a + 4 && r.out == b + 3 && b[2] == 40 ? b[0] + b[1] : 1;
}
