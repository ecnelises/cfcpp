/* cf-test
purpose = "Do not infer bounds of opposite signedness"
clauses = ["range.iota.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
static_assert(!std::invocable<decltype(v::iota), int, unsigned>);
int main() { return 42; }
