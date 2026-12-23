/* cf-test
purpose = "Disable constructors which would bind a reference member to a conversion temporary."
clauses = ["tuple.cnstr"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
static_assert(!std::is_constructible_v<std::tuple<const int &>, short>);
static_assert(!std::is_constructible_v<std::tuple<const int &, int>,
                                       std::pair<short, int>>);
int main() { return 42; }
