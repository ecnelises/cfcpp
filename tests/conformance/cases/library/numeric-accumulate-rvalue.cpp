/* cf-test
purpose = "Pass the running accumulator as an rvalue in both overloads."
clauses = ["accumulate"]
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
  constexpr Sum operator+(int i) && { return Sum{n * 10 + i}; }
};
constexpr int a[] = {4, 2};
static_assert(std::accumulate(a, a + 2, Sum{0}).n == 42);
int main() {
  return std::accumulate(a, a + 2, 0,
                         [](int &&n, int i) { return n * 10 + i; });
}
