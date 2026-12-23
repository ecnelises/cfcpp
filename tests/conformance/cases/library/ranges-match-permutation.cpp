/* cf-test
purpose = "Distinguish equal membership from equal multiplicities."
clauses = ["alg.is.permutation"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {2, 40, 40, 5}, b[] = {2, 5, 40, 40}, c[] = {2, 5, 5, 40};
  return std::ranges::is_permutation(a, b) && !std::ranges::is_permutation(a, c)
             ? 42
             : 1;
}
