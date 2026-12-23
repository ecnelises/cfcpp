/* cf-test
purpose = "Reject Boolean and floating bounds for indices"
clauses = ["range.iota.overview"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
static_assert(!std::invocable<decltype(v::indices), double>);
static_assert(!std::invocable<decltype(v::indices), bool>);
int main() { return 42; }
