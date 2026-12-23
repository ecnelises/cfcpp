/* cf-test
purpose = "Reject writes through the const view in a dependent requirement."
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
template <class R>
concept Writable = requires(R &r) { *r.begin() = 1; };
int main() {
  int x[] = {1, 42};
  auto c = std::views::as_const(x);
  static_assert(!Writable<decltype(c)>);
  return c[1];
}
