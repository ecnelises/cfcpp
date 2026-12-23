/* cf-test
purpose = "Keep unmatched occurrences from either sorted range."
clauses = ["set.symmetric.difference"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {2, 2, 8}, b[] = {2, 8, 40};
  int c[4];
  auto r = std::ranges::set_symmetric_difference(a, b, c);
  return r.in1 == a + 3 && r.in2 == b + 3 && r.out == c + 2 ? c[0] + c[1] : 1;
}
