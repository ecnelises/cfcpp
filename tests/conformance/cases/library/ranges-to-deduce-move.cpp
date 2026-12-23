/* cf-test
purpose = "Move a bound argument while deducing the destination class template."
clauses = ["range.utility.conv.adaptors","range.utility.conv.to"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_to_container = 202202}
*/
#include <ranges>
#include <vector>
#include <type_traits>
#include <memory>
template <class T> struct R {
  int n;
  R(T (&a)[2], std::unique_ptr<int> b) : n(a[0] + a[1] + *b) {}
};
int main() {
  int a[] = {20, 19};
  auto dst = std::ranges::to<R>(std::make_unique<int>(3));
  return (a | std::move(dst)).n;
}
