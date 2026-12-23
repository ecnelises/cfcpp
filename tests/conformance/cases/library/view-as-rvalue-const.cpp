/* cf-test
purpose = "Propagate const from an owning base to moved elements."
clauses = ["range.as.rvalue.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_as_rvalue = 202207}
*/
#include <ranges>
#include <type_traits>
#include <utility>
#include <iterator>
#include <vector>
int main() {
  auto v = std::vector<int>{40, 2} | std::views::as_rvalue;
  auto &c = std::as_const(v);
  static_assert(std::is_same_v<decltype(*c.begin()), const int &&>);
  return *c.begin() + *(c.end() - 1);
}
