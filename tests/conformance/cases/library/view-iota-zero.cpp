/* cf-test
purpose = "Represent an empty sequence of indices"
clauses = ["range.iota.overview"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
constexpr auto s = v::indices(0);
static_assert(s.empty());
static_assert(s.size() == 0);
int main() { return 42; }
