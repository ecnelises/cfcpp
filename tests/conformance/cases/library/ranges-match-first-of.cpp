/* cf-test
purpose = "Use projection on the searched sequence for first-of matching."
clauses = ["alg.find.first.of"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
struct S {
  int x;
};
int main() {
  S a[] = {{1}, {2}, {40}};
  int b[] = {40, 2};
  auto p = std::ranges::find_first_of(a, b, {}, &S::x);
  return p == a + 1 ? p->x + b[0] : 1;
}
