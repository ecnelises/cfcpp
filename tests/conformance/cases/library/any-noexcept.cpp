/* cf-test
purpose = "Move and swap are nonthrowing and bad_any_cast derives from bad_cast"
clauses = ["any.cons","any.modifiers","any.bad.any.cast"]
mode = "constexpr"
*/
#include <any>
static_assert(std::is_nothrow_move_constructible_v<std::any>);
static_assert(std::is_nothrow_swappable_v<std::any>);
static_assert(std::is_base_of_v<std::bad_cast, std::bad_any_cast>);
