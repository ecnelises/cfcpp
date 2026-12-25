/* cf-test
purpose = "The nullptr_t special case participates in direct construction but not implicit conversion, assignment, or reference binding."
clauses = ["meta.unary.prop", "meta.rel", "dcl.init", "conv.bool"]
mode = "constexpr"
*/
#include <type_traits>
using N = decltype(nullptr);
static_assert(std::is_constructible_v<bool, N>);
static_assert(std::is_trivially_constructible_v<bool, N>);
static_assert(std::is_nothrow_constructible_v<bool, const N&>);
static_assert(!std::is_constructible_v<const bool&, N>);
static_assert(!std::is_convertible_v<N, bool>);
static_assert(!std::is_nothrow_convertible_v<N, bool>);
static_assert(!std::is_assignable_v<bool&, N>);
static_assert(std::is_convertible_v<N, int*>);
static_assert(std::is_convertible_v<int*, bool>);
