/* cf-test
purpose = "Implicit convertibility is inherited from both element types"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
using S = std::pair<int, int>;
using D = std::pair<long, long>;
static_assert(std::is_convertible_v<S, D>);
int main() { return 42; }
