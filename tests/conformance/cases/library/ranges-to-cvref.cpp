/* cf-test
purpose = "Pass bound arguments with the cv-qualification of their closure."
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
struct R {
  int n;
  R(int (&a)[2], int &b) : n(a[0] + b) {}
  R(int (&a)[2], const int &b) : n(a[1] + b) {}
};
int main() {
  int a[] = {10, 12};
  auto dst = std::ranges::to<R>(10);
  const auto copy = dst;
  return dst(a).n + copy(a).n;
}
