/* cf-test
purpose = "Keep the first complete record of each equivalent projected run."
clauses = ["alg.unique"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct S {
  int k;
  int v;
};
int main() {
  S a[] = {{0, 40}, {0, 7}, {1, 2}, {1, 9}};
  auto t = std::ranges::unique(a, {}, &S::k);
  return t.begin() == a + 2 && t.end() == a + 4 ? a[0].v + a[1].v : 1;
}
