/* cf-test
purpose = "A value tuple supports default and move construction and move assignment."
clauses = ["tuple.cnstr"]
mode = "run"
result = 42
hosted = true
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
using T = std::tuple<int, short>;
static_assert(std::is_default_constructible_v<T> &&
              std::is_move_constructible_v<T> && std::is_move_assignable_v<T>);
int main() { return 42; }
