/* cf-test
purpose = "Preserve an array reference through braced deduction."
clauses = ["range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  int x[] = {42};
  auto e = std::ranges::elements_of{x};
  return e.range[0];
}
