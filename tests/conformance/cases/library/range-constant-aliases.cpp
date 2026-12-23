/* cf-test
purpose = "Define constant iterator aliases from the actual result of range access in C++26"
clauses = ["ranges.syn","range.access.cbegin","range.access.cend"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
using A = int[2];
static_assert(std::same_as<std::ranges::const_iterator_t<A>,
                           decltype(std::ranges::cbegin(std::declval<A &>()))>);
static_assert(std::same_as<std::ranges::const_sentinel_t<A>,
                           decltype(std::ranges::cend(std::declval<A &>()))>);
int main() { return 42; }
