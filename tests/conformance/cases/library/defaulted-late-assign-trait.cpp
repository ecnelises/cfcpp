/* cf-test
purpose = "Copy assignment defaulted after its first declaration remains non-trivial."
clauses = ["dcl.fct.def.default", "class.copy.assign", "meta.unary.prop"]
mode = "constexpr"
*/
#include <type_traits>
struct X { int n; X &operator=(const X &) noexcept; };
X &X::operator=(const X &) noexcept = default;
static_assert(std::is_nothrow_copy_assignable_v<X>);
static_assert(!std::is_trivially_copy_assignable_v<X>);
static_assert(!std::is_trivially_copyable_v<X>);
