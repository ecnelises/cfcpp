/* cf-test
purpose = "Prefer equivalent left records before excess right records."
clauses = ["set.union"]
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
  S a[] = {{1, 40}, {1, 2}}, b[] = {{1, 3}, {1, 5}, {1, 6}}, c[5];
  auto r = std::ranges::set_union(a, b, c, {}, &S::k, &S::k);
  return r.out == c + 3 && c[2].x == 6 ? c[0].x + c[1].x : 1;
}
