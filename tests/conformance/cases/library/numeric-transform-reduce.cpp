/* cf-test
purpose = "Reduce unary transforms and binary products with and without supplied operations."
clauses = ["transform.reduce"]
mode = "run"
result = 42
hosted = true
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
constexpr int a[] = {1, 2, 3};
constexpr int b[] = {2, 5, 10};
static_assert(std::transform_reduce(a, a + 3, b, 0) == 42);
static_assert(std::transform_reduce(a, a + 3, b, 0, std::plus<>{},
                                    std::multiplies<>{}) == 42);
int main() {
  return std::transform_reduce(a, a + 3, 28, std::plus<>{},
                               [](int i) { return i * i; });
}
