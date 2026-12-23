/* cf-test
purpose = "Use projected keys for both directions of permutation."
clauses = ["alg.permutation.generators"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct S {
  int n;
};
int main() {
  S a[] = {{2}, {40}};
  auto x = std::ranges::next_permutation(a, {}, &S::n);
  auto y = std::ranges::prev_permutation(a, {}, &S::n);
  return x.found && y.found && a[0].n == 2 ? a[0].n + a[1].n : 1;
}
