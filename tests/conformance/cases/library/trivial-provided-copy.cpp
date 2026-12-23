/* cf-test
purpose = "A user-provided copy constructor affects trivial copying independently of default construction."
clauses = ["class.prop","meta.unary.prop","class.default.ctor","class.copy.ctor"]
mode = "constexpr"
*/
#include <type_traits>
struct T {
  T() = default;
  T(const T &) {}
};
static_assert(!std::is_trivially_copyable_v<T>);
static_assert(std::is_trivially_default_constructible_v<T>);
