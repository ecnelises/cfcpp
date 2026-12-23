/* cf-test
purpose = "Two signed integer elements produce a strong ordering"
clauses = ["pairs.spec"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
#include <compare>
using P = std::pair<int, long>;
static_assert(std::is_same_v<decltype(P{} <=> P{}), std::strong_ordering>);
int main() { return 42; }
