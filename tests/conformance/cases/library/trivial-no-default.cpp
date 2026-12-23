/* cf-test
purpose = "A class with only a converting constructor lacks any eligible default constructor."
clauses = ["class.prop","meta.unary.prop","class.default.ctor","class.copy.ctor"]
mode = "constexpr"
*/
#include <type_traits>
struct T {
  T(int) {}
};
static_assert(!std::is_trivial_v<T>);
static_assert(std::is_trivially_copyable_v<T>);
