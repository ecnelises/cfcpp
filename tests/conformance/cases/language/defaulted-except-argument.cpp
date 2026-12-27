/* cf-test
purpose = "A potentially throwing default argument for a base or member initializer contributes to the enclosing constructor's exception specification."
clauses = ["except.spec", "expr.unary.noexcept", "class.default.ctor", "meta.unary.prop"]
mode = "constexpr"
*/
#include <type_traits>
int next();
struct Empty { Empty(int = next()) noexcept; };
struct Member { Empty e; };
struct Base : Empty { Base() = default; };
struct Explicit { Empty e; Explicit() noexcept = default; };
struct Override { Empty e{42}; };
static_assert(!noexcept(Base()));
static_assert(!std::is_nothrow_default_constructible_v<Member>);
static_assert(!std::is_nothrow_default_constructible_v<Base>);
static_assert(std::is_nothrow_default_constructible_v<Explicit>);
static_assert(std::is_nothrow_default_constructible_v<Override>);
static_assert(noexcept(Empty(42)));
