/* cf-test
purpose = "Enumerate each element from zero and write through the tuple reference."
clauses = ["range.enumerate.overview", "range.enumerate.view", "range.enumerate.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_enumerate = 202302 }
*/
#include <ranges>
#include <tuple>
int main() {
  int a[]{18, 23};
  for (auto [i, x] : a | std::views::enumerate) x += i;
  return a[0] + a[1];
}
