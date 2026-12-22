/* cf-test
purpose = "Bounded array factories, array covariance, copies and default construction with pointer deleters are excluded."
clauses = ["unique.ptr.single.ctor","unique.ptr.runtime.ctor","unique.ptr.create","meta.unary.prop"]
mode = "constexpr"
*/
#include <memory>
#include <type_traits>
struct B {};
struct D : B {};
using P = std::unique_ptr<int>;
static_assert(!std::is_copy_constructible_v<P> && !std::is_copy_assignable_v<P>);
static_assert(std::is_nothrow_move_constructible_v<P> && std::is_nothrow_move_assignable_v<P>);
static_assert(!std::is_default_constructible_v<std::unique_ptr<int, void(*)(int*)>>);
static_assert(!std::is_convertible_v<int*, P>);
static_assert(std::is_constructible_v<std::unique_ptr<const int[]>, int*>);
static_assert(!std::is_constructible_v<std::unique_ptr<B[]>, D*>);
static_assert(!std::is_convertible_v<std::unique_ptr<D[]>, std::unique_ptr<B[]>>);
template<class T> concept Creatable = requires { std::make_unique<T>(3); };
static_assert(!Creatable<int[3]> && Creatable<int[]>);
