/* cf-test
purpose = "Reduce into a move-constructible value with no assignment operator."
clauses = ["reduce"]
mode = "run"
result = 42
hosted = true
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
struct N {
  int v;
  constexpr N(int i) : v(i) {}
  constexpr N(N &&) = default;
  N &operator=(N &&) = delete;
};
constexpr N add(const N &a, const N &b) { return N(a.v + b.v); }
constexpr int a[] = {20, 22};
static_assert(std::reduce(a, a + 2, N(0), add).v == 42);
int main() { return std::reduce(a, a + 2, N(0), add).v; }
