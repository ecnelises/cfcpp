/* cf-test
purpose = "Deduce the base view and expose read-only lvalues."
clauses = ["range.as.const.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_as_const = 202207}
*/
#include <ranges>
#include <type_traits>
#include <iterator>
int main() {
  int a[] = {40, 2};
  std::ranges::as_const_view view(a);
  static_assert(std::is_same_v<decltype(*view.begin()), const int &>);
  return view[0] + view[1];
}
