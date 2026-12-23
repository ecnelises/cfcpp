/* cf-test
purpose = "A non-assignable element disables both assignments."
clauses = ["tuple.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
using T = std::tuple<int, const int>;
static_assert(!std::is_copy_assignable_v<T> && !std::is_move_assignable_v<T>);
int main() { return 42; }
