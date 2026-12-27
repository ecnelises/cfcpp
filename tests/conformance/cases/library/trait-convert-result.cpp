/* cf-test
purpose = "Only a matching class prvalue elides transfer of the conversion function result."
clauses = ["meta.rel", "class.conv.fct", "dcl.init", "class.copy.elision", "class.dtor"]
mode = "constexpr"
*/
#include <type_traits>
struct Locked { Locked(const Locked &) = delete; };
struct Derived : Locked {};
struct Throwing { Throwing(const Throwing &); };
struct Explicit { explicit Explicit(const Explicit &) noexcept; };
struct Dangerous { Dangerous(int) noexcept; ~Dangerous() noexcept(false); };
struct Child : Dangerous {};
struct Value { operator Locked() noexcept; };
struct View { operator Locked &() noexcept; };
struct Slice { operator Derived &() noexcept; };
struct Temporary { operator Derived() noexcept; };
struct Costly { operator Throwing &() noexcept; };
struct Direct { operator Explicit &() noexcept; };
static_assert(std::is_nothrow_convertible_v<Value, Locked>);
static_assert(!std::is_convertible_v<View, Locked>);
static_assert(!std::is_convertible_v<Slice, Locked>);
static_assert(!std::is_convertible_v<Temporary, Locked>);
static_assert(!std::is_nothrow_convertible_v<Costly, Throwing>);
static_assert(std::is_nothrow_convertible_v<Direct, Explicit>);
static_assert(!std::is_nothrow_convertible_v<int, Dangerous>);
static_assert(!std::is_nothrow_convertible_v<Dangerous &, Dangerous>);
static_assert(!std::is_nothrow_convertible_v<Child &, Dangerous>);
static_assert(std::is_nothrow_convertible_v<Child &, const Dangerous &>);
