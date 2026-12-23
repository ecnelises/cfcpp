/* cf-test
purpose = "Reach both ends without writing when one input is empty."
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
  int a[] = {2, 40};
  int b[2]{};
  auto r = std::ranges::set_intersection(a, a + 2, a, a, b);
  return r.in1 == a + 2 && r.in2 == a && r.out == b ? 42 : 1;
}
