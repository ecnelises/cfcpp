/* cf-test
purpose = "A class with no eligible copy or move operation is not trivially copyable."
clauses = ["class.prop","meta.unary.prop","class.default.ctor","class.copy.ctor"]
mode = "constexpr"
*/
#include <type_traits>
struct T {
  T() = default;
  T(const T &) = delete;
  T &operator=(const T &) = delete;
};
static_assert(!std::is_trivially_copyable_v<T>);
static_assert(!std::is_trivial_v<T>);
static_assert(std::is_trivially_default_constructible_v<T>);
