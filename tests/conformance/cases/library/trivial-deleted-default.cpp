/* cf-test
purpose = "A deleted default constructor cannot serve as the eligible trivial default constructor."
clauses = ["class.prop","meta.unary.prop","class.default.ctor","class.copy.ctor"]
mode = "constexpr"
*/
#include <type_traits>
struct T {
  T() = delete;
};
static_assert(!std::is_trivial_v<T>);
static_assert(std::is_trivially_copyable_v<T>);
