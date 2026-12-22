/* cf-test
purpose = "Exception specifications propagate the selected construction, assignment and swap operations"
clauses = ["variant.ctor","variant.assign","variant.swap"]
mode = "constexpr"
*/
#include <variant>
using V = std::variant<int, long>;
static_assert(std::is_nothrow_default_constructible_v<V>);
static_assert(std::is_nothrow_move_constructible_v<V>);
static_assert(std::is_nothrow_move_assignable_v<V>);
static_assert(noexcept(V(3)));
static_assert(noexcept(std::declval<V &>().swap(std::declval<V &>())));
