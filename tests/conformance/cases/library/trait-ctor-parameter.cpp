/* cf-test
purpose = "A by-value constructor parameter requires accessible transfer and destruction even when overload resolution succeeded."
clauses = ["meta.unary.prop", "meta.rel", "class.copy.ctor", "class.dtor", "expr.call"]
mode = "constexpr"
*/
#include <type_traits>
template<class T> struct Box { Box(T) noexcept; };
struct Locked { Locked(const Locked &) = delete; };
struct Hidden { private: Hidden(const Hidden &); };
struct Immortal { ~Immortal() = delete; };
struct Throwing { Throwing(const Throwing &); };
struct Dangerous { ~Dangerous() noexcept(false); };
int extra();
struct Default { Default(const Default &, int = extra()) noexcept; };
struct Movable { Movable(const Movable &) = delete; Movable(Movable &&) noexcept; };
struct Source { operator Locked() noexcept; };
static_assert(!std::is_constructible_v<Box<Locked>, Locked>);
static_assert(!std::is_convertible_v<Locked &, Box<Locked>>);
static_assert(!std::is_constructible_v<Box<Hidden>, const Hidden &>);
static_assert(!std::is_convertible_v<Hidden, Box<Hidden>>);
static_assert(!std::is_constructible_v<Box<Immortal>, Immortal &&>);
static_assert(!std::is_convertible_v<Immortal &, Box<Immortal>>);
static_assert(!std::is_nothrow_constructible_v<Box<Throwing>, Throwing &>);
static_assert(!std::is_nothrow_convertible_v<Throwing &, Box<Throwing>>);
static_assert(!std::is_nothrow_constructible_v<Box<Dangerous>, Dangerous &&>);
static_assert(!std::is_nothrow_convertible_v<Dangerous &, Box<Dangerous>>);
static_assert(!std::is_nothrow_constructible_v<Box<Default>, Default &>);
static_assert(std::is_nothrow_constructible_v<Box<Movable>, Movable>);
static_assert(!std::is_constructible_v<Box<Movable>, Movable &>);
static_assert(std::is_nothrow_constructible_v<Box<Locked>, Source>);
