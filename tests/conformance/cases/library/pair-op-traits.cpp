/* cf-test
purpose = "An ordinary scalar pair keeps trivial constructors and is not an aggregate"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
using T = std::pair<int, int>;
static_assert(std::is_trivially_move_constructible_v<T> &&
              std::is_trivially_copy_constructible_v<T> &&
              !std::is_aggregate_v<T> && std::is_move_assignable_v<T>);
int main() { return 42; }
