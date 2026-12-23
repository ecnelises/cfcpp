/* cf-test
purpose = "Constrain both members of a converting result operation."
clauses = ["algorithms.results"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
using A = std::ranges::in_out_result<int *, int *>;
using B = std::ranges::in_out_result<const int *, const int *>;
static_assert(std::is_convertible_v<A, B>);
static_assert(!std::is_convertible_v<B, A>);
int main() { return 42; }
