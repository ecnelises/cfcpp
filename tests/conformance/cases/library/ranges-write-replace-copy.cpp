/* cf-test
purpose = "Copy values to a different type while leaving the inputs intact."
clauses = ["alg.replace"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {1, 2};
  long b[2];
  auto r = std::ranges::replace_copy(a, b, 1, 40L);
  return a[0] == 1 && r.in == a + 2 && r.out == b + 2 ? b[0] + b[1] : 1;
}
