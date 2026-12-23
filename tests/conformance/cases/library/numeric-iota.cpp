/* cf-test
purpose = "Fill the output with the specified starting value and its successors."
clauses = ["numeric.iota"]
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
  int a[4];
  std::iota(a, a + 4, 39);
  return a[0] == 39 && a[2] == 41 ? a[3] : 1;
}
static_assert(f() == 42);
int main() { return f(); }
