/* cf-test
purpose = "Respect the comparison order for repeated keys."
clauses = ["equal.range","binary.search"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {50, 40, 40, 2};
  auto r = std::ranges::equal_range(a, 40, std::ranges::greater{});
  return r.begin() == a + 1 && r.end() == a + 3 &&
                 std::ranges::binary_search(a, 2, std::ranges::greater{})
             ? *r.begin() + 2
             : 1;
}
