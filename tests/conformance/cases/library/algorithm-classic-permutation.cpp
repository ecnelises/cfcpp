/* cf-test
purpose = "Preserve multiplicities with length checks in both iterator forms."
clauses = ["alg.is.permutation"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <compare>
int main() {
  int a[] = {2, 40, 40}, b[] = {40, 2, 40};
  return std::is_permutation(a, a + 3, b, b + 3) &&
                 std::is_permutation(a, a + 3, b) &&
                 !std::is_permutation(a, a + 3, b, b + 2)
             ? 42
             : 1;
}
