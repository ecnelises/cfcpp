/* cf-test
purpose = "Locate a subrange of projected keys and test membership."
clauses = ["equal.range","binary.search"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct S {
  int n;
};
int main() {
  S a[] = {{2}, {40}, {40}, {43}};
  auto q = std::ranges::equal_range(a, 40, {}, &S::n);
  return q.begin() == a + 1 && q.size() == 2 &&
                 std::ranges::binary_search(a, 2, {}, &S::n)
             ? q[0].n + 2
             : 1;
}
