/* cf-test
purpose = "Use left-before-right ordering when projected keys compare equal."
clauses = ["alg.merge"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct S {
  int k, x;
};
int main() {
  S a[] = {{1, 2}, {2, 4}}, b[] = {{1, 40}, {3, 5}}, c[4];
  auto r = std::ranges::merge(a, b, c, {}, &S::k, &S::k);
  return r.out == c + 4 && c[0].x == 2 && c[2].x == 4 ? c[0].x + c[1].x : 1;
}
