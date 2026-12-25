/* cf-test
purpose = "A copy constructor defaulted out of class is user-provided and non-trivial."
clauses = ["dcl.fct.def.default", "class.copy.ctor", "meta.unary.prop"]
mode = "constexpr"
*/
#include <type_traits>
struct X { int n; X(const X &); };
X::X(const X &) = default;
static_assert(std::is_copy_constructible_v<X>);
static_assert(!std::is_trivially_copy_constructible_v<X>);
static_assert(!std::is_trivially_copyable_v<X>);
static_assert(!std::is_nothrow_copy_constructible_v<X>);
