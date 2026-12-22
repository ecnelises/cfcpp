/* cf-test
purpose = "Repeated alternatives reject type tags but allow distinct valid index tags"
clauses = ["variant.ctor"]
mode = "constexpr"
*/
#include <variant>
using V = std::variant<int, int>;
static_assert(!std::is_constructible_v<V, std::in_place_type_t<int>, int>);
static_assert(std::is_constructible_v<V, std::in_place_index_t<1>, int>);
static_assert(!std::is_constructible_v<V, std::in_place_index_t<2>, int>);
