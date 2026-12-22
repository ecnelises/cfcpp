/* cf-test
purpose = "Invocability and the invocation result type preserve cv and value category for member access including ill-formed candidates."
clauses = ["meta.rel","meta.trans.other","func.require"]
mode = "constexpr"
*/
#include <type_traits>
struct X {
    int n;
    int f(int x) const noexcept { return n + x; }
};
using F = decltype(&X::f);
using M = decltype(&X::n);
static_assert(std::is_invocable_v<F,X&,int>);
static_assert(std::is_nothrow_invocable_v<F,const X*,int>);
static_assert(std::is_invocable_r_v<long,F,X,int>);
static_assert(std::is_nothrow_invocable_r_v<void,F,X,int>);
static_assert(!std::is_invocable_v<F,X&>);
static_assert(!std::is_invocable_v<F,int,int>);
static_assert(!std::is_invocable_v<M,X&,int>);
static_assert(!std::is_invocable_r_v<int*,F,X,int>);
static_assert(std::is_same_v<std::invoke_result_t<M,const X&>,const int&>);
static_assert(std::is_same_v<std::invoke_result_t<M,X>,int&&>);
