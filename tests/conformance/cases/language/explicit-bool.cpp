/* cf-test
purpose = "The constant expression in an explicit specifier controls the availability of implicit conversion."
clauses = ["class.conv.ctor","meta.unary.prop"]
mode = "constexpr"
*/
#include <type_traits>
template<bool E> struct Flag {
  int n;
  explicit(E) constexpr Flag(int a) : n(a) {}
};
static_assert(std::is_constructible_v<Flag<true>, int>);
static_assert(!std::is_convertible_v<int, Flag<true>>);
static_assert(std::is_convertible_v<int, Flag<false>>);
constexpr Flag<false> f=42;
static_assert(f.n==42);
