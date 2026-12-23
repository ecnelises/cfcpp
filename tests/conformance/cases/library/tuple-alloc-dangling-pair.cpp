/* cf-test
purpose = "Reject a dangling element when converting a pair with a supplied allocator."
clauses = ["tuple.cnstr","allocator.uses.construction"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <memory>
#include <tuple>
#include <utility>
using A = std::allocator<int>;
using T = std::tuple<const int &, int>;
static_assert(!std::is_constructible_v<T, std::allocator_arg_t, const A &,
                                       std::pair<short, int>>);
int main() { return 42; }
