/* cf-test
purpose = "A by-value copy assignment operator participates in the eligible operations of its class."
clauses = ["class.prop","meta.unary.prop","class.default.ctor","class.copy.assign"]
mode = "constexpr"
*/
#include <type_traits>
struct T {
  T &operator=(T) { return *this; }
};
static_assert(!std::is_trivially_copyable_v<T>);
static_assert(std::is_trivially_default_constructible_v<T>);
