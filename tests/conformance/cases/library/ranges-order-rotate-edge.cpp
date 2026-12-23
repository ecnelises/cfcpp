/* cf-test
purpose = "Check both boundary choices for the middle iterator."
clauses = ["alg.rotate"]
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
  auto x = std::ranges::rotate(a, a);
  auto y = std::ranges::rotate(a, a + 2);
  return x.empty() && x.begin() == a + 2 && y.begin() == a ? a[0] + a[1] : 1;
}
