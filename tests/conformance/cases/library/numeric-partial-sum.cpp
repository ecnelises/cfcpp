/* cf-test
purpose = "Compute prefixes in place using the rvalue addition operator of the accumulator."
clauses = ["partial.sum"]
mode = "run"
result = 42
hosted = true
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
struct Sum {
  int n;
  constexpr Sum operator+(const Sum &x) && { return Sum{n + x.n}; }
};
constexpr int f() {
  Sum a[] = {{12}, {20}, {10}};
  auto p = std::partial_sum(a, a + 3, a);
  return p == a + 3 && a[1].n == 32 ? a[2].n : 1;
}
static_assert(f() == 42);
int main() { return f(); }
