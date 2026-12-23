/* cf-test
purpose = "Widen before subtracting endpoints near the limits of int"
clauses = ["range.iota.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
constexpr auto s = v::iota(-2147483647 - 1, 2147483647);
static_assert(v::iota(-2147483647, 2147483647).size() == 4294967294u);
static_assert(s.end() - s.begin() == 4294967295LL);
int main() { return 42; }
