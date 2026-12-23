/* cf-test
purpose = "Return both final positions when skipping a specified value."
clauses = ["alg.remove"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {0, 40, 0, 2};
  int b[2];
  auto r = std::ranges::remove_copy(a, b, 0);
  return r.in == a + 4 && r.out == b + 2 ? b[0] + b[1] : 1;
}
