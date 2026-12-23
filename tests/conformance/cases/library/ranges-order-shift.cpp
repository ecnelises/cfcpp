/* cf-test
purpose = "Check the kept subranges returned by both shift directions."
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
  int a[] = {1, 2, 40, 0};
  auto x = std::ranges::shift_left(a, 1);
  auto y = std::ranges::shift_right(a, 1);
  return x.begin() == a && x.size() == 3 && y.begin() == a + 1 && y.size() == 3
             ? a[1] + a[2]
             : 1;
}
