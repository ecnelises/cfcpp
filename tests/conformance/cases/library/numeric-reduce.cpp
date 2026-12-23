/* cf-test
purpose = "Handle reduction with default or explicit identity and an empty input."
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
constexpr int a[] = {6, 7};
static_assert(std::reduce(a, a + 2) == 13);
static_assert(std::reduce(a, a, 42) == 42);
int main() { return std::reduce(a, a + 2, 1, std::multiplies<>{}); }
