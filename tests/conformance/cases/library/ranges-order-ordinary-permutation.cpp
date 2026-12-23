/* cf-test
purpose = "Traverse permutations using a descending comparison."
clauses = ["alg.permutation.generators"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {2, 40};
  bool p = std::prev_permutation(a, a + 2, std::greater<>());
  bool q = std::next_permutation(a, a + 2, std::greater<>());
  return p && q && a[0] == 2 ? a[0] + a[1] : 1;
}
