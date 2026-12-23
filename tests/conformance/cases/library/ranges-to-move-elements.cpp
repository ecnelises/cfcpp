/* cf-test
purpose = "Transfer ownership of the elements of an as_rvalue view."
clauses = ["range.utility.conv.to","range.as.rvalue"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_to_container = 202202,__cpp_lib_ranges_as_rvalue = 202207}
*/
#include <ranges>
#include <vector>
#include <type_traits>
#include <memory>
int main() {
  std::unique_ptr<int> a[] = {std::make_unique<int>(42)};
  auto v = std::ranges::to<std::vector<std::unique_ptr<int>>>(
      a | std::views::as_rvalue);
  return !a[0] ? *v[0] : 0;
}
