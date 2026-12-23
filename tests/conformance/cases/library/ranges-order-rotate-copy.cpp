/* cf-test
purpose = "Copy suffix and prefix into a separate destination."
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
  int a[] = {40, 5, 2}, b[3];
  auto r = std::ranges::rotate_copy(a, a + 1, b);
  return r.in == a + 3 && r.out == b + 3 && b[0] == 5 ? b[1] + b[2] : 1;
}
