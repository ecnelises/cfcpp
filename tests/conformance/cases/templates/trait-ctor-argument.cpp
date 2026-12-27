/* cf-test
purpose = "Use the selected default argument and dependent exception condition only when needed for the construction query."
clauses = ["meta.unary.prop", "meta.rel", "temp.inst", "except.spec", "dcl.fct.default"]
mode = "constexpr"
*/
#include <type_traits>
struct Good { static int value() noexcept; };
struct Risk { static int value(); };
struct Missing {};
template<class T> struct Box {
  Box(T, int = T::value()) noexcept(sizeof(T) > 0);
};
static_assert(std::is_nothrow_constructible_v<Box<Good>, Good>);
static_assert(!std::is_nothrow_constructible_v<Box<Risk>, Risk>);
static_assert(std::is_nothrow_convertible_v<Good, Box<Good>>);
static_assert(!std::is_nothrow_convertible_v<Risk, Box<Risk>>);
static_assert(std::is_nothrow_constructible_v<Box<Risk>, Risk, int>);
static_assert(std::is_nothrow_constructible_v<Box<Missing>, Missing, int>);
