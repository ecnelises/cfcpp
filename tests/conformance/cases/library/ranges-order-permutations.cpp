/* cf-test
purpose = "Enumerate the six permutations and check the reset order."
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
  int a[] = {1, 2, 40};
  int n = 1;
  while (std::ranges::next_permutation(a).found)
    ++n;
  if (n != 6 || a[0] != 1)
    return 1;
  auto r = std::ranges::prev_permutation(a);
  return r.in == a + 3 && !r.found ? a[0] + a[1] : 2;
}
