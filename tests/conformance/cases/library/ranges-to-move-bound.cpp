/* cf-test
purpose = "Forward a move-only bound argument from an rvalue conversion closure."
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
struct R {
  int n;
  R(int (&a)[2], std::unique_ptr<int> b) : n(a[0] + a[1] + *b) {}
};
int main() {
  int a[] = {20, 19};
  auto dst = std::ranges::to<R>(std::make_unique<int>(3));
  return (a | std::move(dst)).n;
}
