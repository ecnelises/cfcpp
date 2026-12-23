/* cf-test
purpose = "Const elements suppress both forms of assignment"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
static_assert(!std::is_copy_assignable_v<std::pair<const int, int>>);
static_assert(!std::is_move_assignable_v<std::pair<const int, int>>);
int main() { return 42; }
