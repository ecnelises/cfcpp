/* cf-test
purpose = "Distinguish merging all values from merging maximum multiplicities."
clauses = ["alg.merge","set.union"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {2, 40}, b[] = {2, 40, 40};
  int c[5];
  auto e = std::merge(a, a + 2, b, b + 3, c);
  if (e != c + 5 || c[1] != 2 || c[2] != 40)
    return 1;
  e = std::set_union(a, a + 2, b, b + 3, c);
  return e == c + 3 && c[2] == 40 ? c[0] + c[1] : 2;
}
