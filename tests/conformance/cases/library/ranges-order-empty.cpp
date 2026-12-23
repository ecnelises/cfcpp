/* cf-test
purpose = "Empty and singleton sequences have no other permutation."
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
  int a[] = {42};
  auto x = std::ranges::next_permutation(a, a);
  auto y = std::ranges::prev_permutation(a);
  return !x.found && !y.found && x.in == a && y.in == a + 1 ? a[0] : 1;
}
