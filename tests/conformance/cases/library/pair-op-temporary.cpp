/* cf-test
purpose = "An element reference cannot bind to a conversion temporary"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <utility>
#include <compare>
#include <concepts>
static_assert(
    !std::is_constructible_v<std::pair<const int &, int>, short, int>);
int main() { return 42; }
