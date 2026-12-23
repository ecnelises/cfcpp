/* cf-test
purpose = "A variadic constructor template can provide nontrivial default construction."
clauses = ["class.prop","meta.unary.prop","class.default.ctor","class.copy.ctor"]
mode = "constexpr"
*/
#include <type_traits>
struct T {
  template <class... U> T(U...) {}
  int n;
};
static_assert(!std::is_trivial_v<T>);
static_assert(std::is_default_constructible_v<T>);
static_assert(!std::is_trivially_default_constructible_v<T>);
static_assert(!std::is_aggregate_v<T>);
