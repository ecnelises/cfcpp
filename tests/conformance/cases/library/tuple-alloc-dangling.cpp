/* cf-test
purpose = "A reference element cannot bind to a conversion temporary with a tagged allocator."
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
using T = std::tuple<const int &>;
static_assert(
    !std::is_constructible_v<T, std::allocator_arg_t, const A &, short>);
int main() { return 42; }
