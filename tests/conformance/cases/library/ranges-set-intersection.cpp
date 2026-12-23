/* cf-test
purpose = "Advance both result iterators even after an early intersection stop."
clauses = ["set.intersection"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {2, 40}, b[] = {2, 40, 40, 41};
  int c[3];
  auto r = std::ranges::set_intersection(a, b, c);
  return r.in1 == a + 2 && r.in2 == b + 4 && r.out == c + 2 ? c[0] + c[1] : 1;
}
