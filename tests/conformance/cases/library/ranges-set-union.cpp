/* cf-test
purpose = "Preserve maximum multiplicities when combining sorted ranges."
clauses = ["set.union"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {2, 2, 40}, b[] = {2, 3, 40, 40};
  int c[6]{};
  auto r = std::ranges::set_union(a, b, c);
  return r.in1 == a + 3 && r.in2 == b + 4 && r.out == c + 5 && c[1] == 2 &&
                 c[2] == 3
             ? c[0] + c[4]
             : 1;
}
