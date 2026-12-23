/* cf-test
purpose = "Project a mutable member lvalue for each call."
clauses = ["alg.foreach"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
struct S {
  int n;
};
int main() {
  S a[] = {{39}, {1}};
  auto r = std::ranges::for_each(a, [](int &x) { ++x; }, &S::n);
  return r.in == a + 2 ? a[0].n + a[1].n : 1;
}
