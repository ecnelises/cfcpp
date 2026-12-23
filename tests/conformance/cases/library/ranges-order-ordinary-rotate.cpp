/* cf-test
purpose = "Check rotation and its inverse through ordinary iterator APIs."
clauses = ["alg.rotate"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {1, 2, 40}, b[3];
  auto it = std::rotate(a, a + 1, a + 3);
  auto out = std::rotate_copy(a, a + 2, a + 3, b);
  return it == a + 2 && out == b + 3 && b[0] == 1 ? b[1] + b[2] : 1;
}
