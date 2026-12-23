/* cf-test
purpose = "Recover the retained prefix after complementary shifts."
clauses = ["alg.shift"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_shift = 202202}
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {1, 2, 3, 4, 5};
  std::ranges::shift_right(a, 2);
  auto p = std::ranges::shift_left(a, 2);
  return p.end() == a + 3 && a[0] == 1 && a[2] == 3 ? 42 : 1;
}
