/* cf-test
purpose = "Both output iterators are the end for an empty range."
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
  int a[] = {42};
  auto x = std::ranges::minmax_element(a, a);
  auto y = std::ranges::minmax_element(a);
  return x.min == a && x.max == a && y.min == y.max ? *y.min : 1;
}
