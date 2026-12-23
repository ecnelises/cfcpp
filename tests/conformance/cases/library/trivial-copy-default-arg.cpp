/* cf-test
purpose = "A copy constructor with trailing default arguments is still a copy constructor."
clauses = ["class.prop","meta.unary.prop","class.default.ctor","class.copy.ctor"]
mode = "constexpr"
*/
#include <type_traits>
struct T {
  T() = default;
  T(const T &, int = 2) {}
};
static_assert(!std::is_trivially_copyable_v<T>);
static_assert(std::is_trivially_default_constructible_v<T>);
