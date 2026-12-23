/* cf-test
purpose = "A default scalar pair can be constant-initialized"
clauses = ["pairs.pair","expr.const"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
constexpr std::pair<int, int> p{};
static_assert(p.first == 0 && p.second == 0);
int main() { return 42; }
