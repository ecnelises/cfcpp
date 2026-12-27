/* cf-test
purpose = "Reference traits account for throwing, inaccessible, deleted and ambiguous construction of a temporary."
clauses = ["meta.unary.prop", "meta.rel", "dcl.init.ref"]
mode = "constexpr"
*/
#include <type_traits>
struct Throwing { Throwing(int); };
struct Deleted { Deleted(int) = delete; };
class Private { Private(int); };
struct A;
struct B { B(A &); };
struct A { operator B(); };
static_assert(std::is_convertible_v<int, const Throwing &>);
static_assert(!std::is_nothrow_convertible_v<int, Throwing &&>);
static_assert(!std::is_nothrow_constructible_v<const Throwing &, int>);
static_assert(!std::is_trivially_constructible_v<const Throwing &, int>);
static_assert(!std::is_constructible_v<Deleted &&, int>);
static_assert(!std::is_convertible_v<int, const Private &>);
static_assert(!std::is_constructible_v<const Private &, int>);
static_assert(!std::is_convertible_v<A &, const B &>);
static_assert(!std::is_constructible_v<B &&, A &>);
