/* cf-test
purpose = "Model semiregular and provide nonthrowing swap."
clauses = ["support.srcloc.class"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
#include <concepts>
static_assert(std::semiregular<L>);
static_assert(std::is_nothrow_swappable_v<L>);
int main() { return 42; }
