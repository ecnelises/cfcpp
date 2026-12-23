/* cf-test
purpose = "Instantiation of an unrelated constructor template cannot change the class properties."
clauses = ["class.prop","meta.unary.prop","class.default.ctor","class.copy.ctor"]
mode = "constexpr"
*/
#include <type_traits>
struct T {
  T() = default;
  template <class U> T(U) {}
};
static_assert(std::is_trivial_v<T>);
int f() {
  T x(1);
  return 1;
}
static_assert(std::is_trivial_v<T>);
static_assert(std::is_trivially_default_constructible_v<T>);
static_assert(!std::is_trivially_constructible_v<T, int>);
