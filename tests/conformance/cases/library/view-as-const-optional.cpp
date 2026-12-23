/* cf-test
purpose = "Adapt an engaged optional reference to a const reference."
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
  int n = 42;
  std::optional<int &> x(n);
  auto v = x | std::views::as_const;
  static_assert(std::is_same_v<decltype(v), std::optional<const int &>>);
  return *v;
}
