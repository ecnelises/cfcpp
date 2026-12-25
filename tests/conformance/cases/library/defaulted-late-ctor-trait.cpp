/* cf-test
purpose = "A later default definition preserves non-triviality and the written exception specification."
clauses = ["dcl.fct.def.default", "meta.unary.prop"]
mode = "constexpr"
*/
#include <type_traits>
struct Late { Late(); };
Late::Late() = default;
struct First { First() = default; };
static_assert(std::is_default_constructible_v<Late>);
static_assert(!std::is_trivially_default_constructible_v<Late>);
static_assert(!std::is_nothrow_default_constructible_v<Late>);
static_assert(std::is_trivially_default_constructible_v<First>);
static_assert(std::is_nothrow_default_constructible_v<First>);
