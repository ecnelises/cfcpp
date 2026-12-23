/* cf-test
purpose = "Transfer ownership by dereferencing a range of move-only values."
clauses = ["range.as.rvalue.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_as_rvalue = 202207}
*/
#include <ranges>
#include <type_traits>
#include <iterator>
#include <vector>
#include <memory>
int main() {
  std::vector<std::unique_ptr<int>> a;
  a.push_back(std::make_unique<int>(42));
  auto r = a | std::views::as_rvalue;
  std::unique_ptr<int> p = *r.begin();
  return !a[0] ? *p : 1;
}
