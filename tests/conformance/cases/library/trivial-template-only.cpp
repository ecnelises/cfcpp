/* cf-test
purpose = "A constructor template suppresses aggregate and implicit default construction before its first use."
clauses = ["class.prop","meta.unary.prop","class.default.ctor","class.copy.ctor"]
mode = "constexpr"
*/
#include <type_traits>
struct T {
  template <class U> T(U) {}
  int x;
};
static_assert(!std::is_aggregate_v<T>);
static_assert(!std::is_trivial_v<T>);
static_assert(std::is_trivially_copyable_v<T>);
static_assert(!std::is_default_constructible_v<T>);
static_assert(!std::is_default_constructible_v<T[2]>);
