/* cf-test
purpose = "Exchange bits between unrelated vectors through ranges::iter_swap."
clauses = ["vector.bool","iterator.cust.swap"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
#include <iterator>
int main() {
  std::vector<bool> a{1};
  std::vector<bool> b{0};
  std::ranges::iter_swap(a.begin(), b.begin());
  return !a[0] && b[0] ? 42 : 1;
}
