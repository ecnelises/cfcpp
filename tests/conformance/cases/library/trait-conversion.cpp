/* cf-test
purpose = "Scalar construction and assignment account for explicitness and the exception specification of user conversions."
clauses = ["meta.unary.prop","meta.rel"]
mode = "constexpr"
*/
#include <type_traits>
struct Explicit { explicit operator int() const noexcept {return 42;} };
struct Throw { operator int() const {return 1;} };
static_assert(std::is_nothrow_constructible_v<int,Explicit>);
static_assert(!std::is_assignable_v<int&,Explicit>);
static_assert(std::is_constructible_v<int,Throw>);
static_assert(!std::is_nothrow_constructible_v<int,Throw>);
static_assert(!std::is_trivially_constructible_v<int,Throw>);
static_assert(std::is_assignable_v<int&,Throw>);
static_assert(!std::is_nothrow_assignable_v<int&,Throw>);
static_assert(!std::is_trivially_assignable_v<int&,Throw>);
