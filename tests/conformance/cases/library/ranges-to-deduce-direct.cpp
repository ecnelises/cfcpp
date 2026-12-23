/* cf-test
purpose = "Deduce the element type from a direct array reference constructor."
clauses = ["range.utility.conv.to"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_to_container = 202202}
*/
#include <ranges>
#include <vector>
#include <type_traits>
template <class T> struct C {
  T n;
  C(T (&a)[2]) : n(a[0] + a[1]) {}
};
int main() {
  int a[] = {20, 22};
  auto v = std::ranges::to<C>(a);
  static_assert(std::is_same_v<decltype(v), C<int>>);
  return v.n;
}
