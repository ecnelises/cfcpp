/* cf-test
purpose = "The exception specification of the chosen user conversion contributes to is_nothrow_convertible."
clauses = ["meta.rel","except.spec"]
mode = "constexpr"
*/
#include <type_traits>
struct A { operator int() const noexcept { return 42; } };
struct B { operator int() const { return 42; } };
static_assert(std::is_nothrow_convertible_v<A,int>);
static_assert(!std::is_nothrow_convertible_v<B,int>);
static_assert(std::is_nothrow_convertible_v<int,long>);
static_assert(std::is_nothrow_convertible_v<void,void>);
static_assert(!std::is_nothrow_convertible_v<int,void>);
