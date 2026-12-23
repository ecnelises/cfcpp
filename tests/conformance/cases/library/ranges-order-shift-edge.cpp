/* cf-test
purpose = "Shifting by zero or by the range length preserves the input."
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
  int a[] = {2, 40};
  auto x = std::ranges::shift_left(a, 0);
  auto y = std::ranges::shift_right(a, 7);
  auto z = std::ranges::shift_left(a, 2);
  return x.size() == 2 && y.begin() == a + 2 && z.end() == a ? a[0] + a[1] : 1;
}
