/* cf-test
purpose = "Project both inputs and stop after the shorter one ends."
clauses = ["alg.transform"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct S {
  int x;
};
struct T {
  int y;
};
int main() {
  S a[] = {{40}, {3}};
  T b[] = {{2}};
  int c[2] = {};
  auto [i, j, o] = std::ranges::transform(
      a, b, c, [](int x, int y) { return x + y; }, &S::x, &T::y);
  return i == a + 1 && j == b + 1 && o == c + 1 && !c[1] ? c[0] : 1;
}
