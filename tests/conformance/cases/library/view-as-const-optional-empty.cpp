/* cf-test
purpose = "Do not dereference a disengaged optional reference when adapting it."
clauses = ["range.as.const.view"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_ranges_as_const = 202311}
*/
#include <ranges>
#include <type_traits>
#include <iterator>
#include <optional>
int main() {
  std::optional<int &> r;
  auto c = std::views::as_const(r);
  return c ? 1 : 42;
}
