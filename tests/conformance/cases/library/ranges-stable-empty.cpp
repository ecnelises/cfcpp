/* cf-test
purpose = "Handle empty input to stable_sort and an empty left merge range."
clauses = ["stable.sort","alg.merge"]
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
  auto e = std::ranges::inplace_merge(a, a);
  std::stable_sort(a, a);
  return e == a + 2 && a[0] == 2 ? 42 : 1;
}
