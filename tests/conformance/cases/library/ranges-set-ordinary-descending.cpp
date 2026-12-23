/* cf-test
purpose = "Propagate descending order through three set algorithms."
clauses = ["set.difference","set.intersection","set.symmetric.difference"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {40, 9}, b[] = {9, 2};
  int c[4];
  auto f = std::greater<>{};
  if (std::set_difference(a, a + 2, b, b + 2, c, f) != c + 1 || c[0] != 40)
    return 1;
  if (std::set_intersection(a, a + 2, b, b + 2, c, f) != c + 1 || c[0] != 9)
    return 2;
  auto e = std::set_symmetric_difference(a, a + 2, b, b + 2, c, f);
  return e == c + 2 ? c[0] + c[1] : 3;
}
