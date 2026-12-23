/* cf-test
purpose = "Preserve the lifetime of a temporary in aggregate list initialization."
clauses = ["range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
struct R {
  int a[1];
  int *begin() { return a; }
  int *end() { return a + 1; }
};
int main() {
  auto e = std::ranges::elements_of{R{{42}}};
  static_assert(std::same_as<decltype(e.range), R &&>);
  return e.range.a[0];
}
