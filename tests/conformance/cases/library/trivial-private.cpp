/* cf-test
purpose = "Eligibility is independent of the unrelated access context used to test constructibility."
clauses = ["class.prop","meta.unary.prop","class.default.ctor","class.copy.ctor"]
mode = "constexpr"
*/
#include <type_traits>
class T {
  T() = default;
  T(const T &) = default;
};
static_assert(std::is_trivial_v<T>);
static_assert(std::is_trivially_copyable_v<T>);
static_assert(!std::is_trivially_default_constructible_v<T>);
