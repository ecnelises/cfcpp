/* cf-test
purpose = "Compose with elements on prvalue tuples without losing references or dangling indices."
clauses = ["range.enumerate.overview", "range.enumerate.view", "range.enumerate.iterator", "range.elements.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_enumerate = 202302 }
*/
#include <ranges>
#include <tuple>
int main() {
  int a[]{20, 21};
  auto e = a | std::views::enumerate;
  auto i = e | std::views::keys;
  auto v = e | std::views::values;
  static_assert(!std::is_reference_v<decltype(*i.begin())>);
  static_assert(std::same_as<decltype(*v.begin()), int&>);
  v[1] += i[1];
  return a[0] + a[1];
}
