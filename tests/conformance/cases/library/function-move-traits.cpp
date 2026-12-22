/* cf-test
purpose = "The move-only wrapper has neither copy construction nor copy assignment"
clauses = ["func.wrap.move.class"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
using F = std::move_only_function<int(int)>;
static_assert(std::is_move_constructible_v<F> &&
              !std::is_copy_constructible_v<F>);
static_assert(!std::is_copy_assignable_v<F>);
int main() { return 42; }
