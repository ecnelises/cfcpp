/* cf-test
purpose = "Expected provides the prescribed aliases and propagates trivial operations and nonthrowing swaps."
clauses = ["expected.object.general","expected.object.cons","expected.object.dtor","expected.object.assign","expected.object.swap"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
using R = std::expected<int, long>;
static_assert(std::is_same_v<R::value_type, int>);
static_assert(std::is_same_v<R::error_type, long>);
static_assert(std::is_same_v<R::unexpected_type, std::unexpected<long>>);
static_assert(std::is_same_v<R::rebind<char>, std::expected<char, long>>);
static_assert(std::is_trivially_copy_constructible_v<R>);
static_assert(std::is_trivially_move_constructible_v<R>);
static_assert(std::is_trivially_destructible_v<R>);
#if __cplusplus >= 202603L
static_assert(std::is_trivially_copy_assignable_v<R>);
static_assert(std::is_trivially_move_assignable_v<R>);
#endif
static_assert(std::is_nothrow_swappable_v<R>);
int main() { return 42; }
