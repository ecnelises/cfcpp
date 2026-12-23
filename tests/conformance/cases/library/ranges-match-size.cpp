/* cf-test
purpose = "Reject differently sized ranges before invoking the predicate."
clauses = ["alg.equal"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {2, 40};
  int b[] = {2, 40, 1};
  int n = 0;
  bool x = std::ranges::equal(a, b, [&](int i, int j) {
    ++n;
    return i == j;
  });
  return !x && !n && std::ranges::equal(a, a + 2, b, b + 2) ? 42 : 1;
}
