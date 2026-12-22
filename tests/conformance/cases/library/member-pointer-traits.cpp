/* cf-test
purpose = "Pointer-to-member types are scalar objects, distinct from ordinary pointers and from each other."
clauses = ["meta.unary.cat","meta.unary.comp","dcl.mptr"]
mode = "constexpr"
*/
#include <type_traits>
struct X {
    int n;
    int f() const noexcept { return n; }
};
using F = decltype(&X::f);
using P = decltype(&X::n);
static_assert(std::is_member_object_pointer_v<P>);
static_assert(std::is_member_pointer_v<const F>);
static_assert(std::is_scalar_v<F> && std::is_object_v<P>);
static_assert(!std::is_member_function_pointer_v<P>);
static_assert(std::is_member_function_pointer_v<F> && !std::is_pointer_v<F>);
static_assert(std::is_same_v<F, int(X::*)() const noexcept>);
static_assert(std::is_same_v<P, int X::*>);
static_assert(!std::is_same_v<F, int(X::*)() const>);
