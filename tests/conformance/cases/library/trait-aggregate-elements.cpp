/* cf-test
purpose = "Test access, transfer, omitted elements, union arity and exception behavior for parenthesized aggregate initialization."
clauses = ["meta.unary.prop", "dcl.init", "dcl.init.aggr", "class.access"]
mode = "constexpr"
*/
#include <type_traits>
struct Ref { int i; int &r; };
struct NoDefault { NoDefault() = delete; };
struct Missing { int i; NoDefault value; };
class Hidden { Hidden(int); };
struct Inaccessible { Hidden member; };
struct Locked { Locked(const Locked &) = delete; };
struct Impossible { Locked member; };
struct Risk { Risk(int); };
struct Converted { Risk member; };
int f();
struct Default { int i; int j = f(); };
union Either { int x; double y; };
static_assert(!std::is_constructible_v<Ref, int>);
static_assert(std::is_trivially_constructible_v<Ref, int, int &>);
static_assert(!std::is_constructible_v<Missing, int>);
static_assert(!std::is_constructible_v<Inaccessible, int>);
static_assert(!std::is_constructible_v<Impossible, Locked &>);
static_assert(std::is_constructible_v<Converted, int>);
static_assert(!std::is_nothrow_constructible_v<Converted, int>);
static_assert(!std::is_trivially_constructible_v<Converted, int>);
static_assert(!std::is_nothrow_constructible_v<Default, int>);
static_assert(!std::is_trivially_constructible_v<Default, int>);
static_assert(std::is_nothrow_constructible_v<Default, int, int>);
static_assert(std::is_constructible_v<Either, int>);
static_assert(!std::is_constructible_v<Either, int, int>);
