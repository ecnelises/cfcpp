/* cf-test
purpose = "Reject a converting pair reference through a temporary and accept an exact reference"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <utility>
#include <compare>
#include <concepts>
using D = std::pair<const int &, int>;
static_assert(!std::is_constructible_v<D, std::pair<short, int>>);
static_assert(std::is_constructible_v<D, const std::pair<int, int> &>);
int main() { return 42; }
