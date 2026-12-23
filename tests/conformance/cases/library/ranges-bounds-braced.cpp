/* cf-test
purpose = "Deduce a braced key from the element or projected value type."
clauses = ["lower.bound","upper.bound","binary.search"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct X {
  int n;
  auto operator<=>(const X &) const = default;
};
int main() {
  X a[] = {{2}, {40}};
  auto x = std::ranges::lower_bound(a, {40});
  auto y = std::upper_bound(a, a + 2, {40});
  return std::ranges::binary_search(a, {2}) && x == a + 1 && y == a + 2
             ? x->n + 2
             : 1;
}
