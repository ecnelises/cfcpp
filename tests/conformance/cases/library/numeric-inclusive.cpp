/* cf-test
purpose = "Include the current input in each inclusive prefix without an initializer."
clauses = ["inclusive.scan"]
mode = "run"
result = 42
hosted = true
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
constexpr int f() {
  int a[] = {4, 6, 32};
  int b[3];
  auto p = std::inclusive_scan(a, a + 3, b);
  return p == b + 3 && b[0] == 4 && b[1] == 10 ? b[2] : 1;
}
static_assert(f() == 42);
int main() { return f(); }
