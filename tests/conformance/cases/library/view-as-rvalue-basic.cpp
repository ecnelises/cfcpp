/* cf-test
purpose = "Expose xvalues while retaining a borrowed common range."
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
constexpr int f() {
  int a[] = {40, 2};
  auto v = a | std::views::as_rvalue;
  static_assert(std::ranges::common_range<decltype(v)>);
  static_assert(std::ranges::borrowed_range<decltype(v)>);
  static_assert(std::is_same_v<decltype(*v.begin()), int &&>);
  return *v.begin() + *(v.end() - 1);
}
static_assert(f() == 42);
int main() { return f(); }
