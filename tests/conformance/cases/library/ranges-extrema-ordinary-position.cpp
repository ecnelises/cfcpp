/* cf-test
purpose = "Compare a reversed individual extremum and paired extremal positions."
clauses = ["alg.min.max"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {2, 40, 40, 2};
  auto r = std::minmax_element(a, a + 4);
  return r.first == a && r.second == a + 2 &&
                 std::max_element(a, a + 4, std::greater<>()) == a
             ? *r.first + *r.second
             : 1;
}
