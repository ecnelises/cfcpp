/* cf-test
purpose = "Select complete records only from the first input range."
clauses = ["set.intersection"]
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
  S a[] = {{1, 40}, {1, 2}, {2, 4}}, b[] = {{1, 5}, {1, 9}}, c[4];
  auto r = std::ranges::set_intersection(a, b, c, {}, &S::k, &S::k);
  return r.out == c + 2 && r.in1 == a + 3 ? c[0].x + c[1].x : 1;
}
