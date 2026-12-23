/* cf-test
purpose = "A converting constructor does not affect the trivial default constructor, even for unknown-bound arrays."
clauses = ["class.prop","meta.unary.prop","class.default.ctor","class.copy.ctor"]
mode = "constexpr"
*/
#include <type_traits>
struct T {
  T() = default;
  T(int) {}
};
static_assert(std::is_trivial_v<T>);
static_assert(std::is_trivial_v<T[]>);
static_assert(std::is_trivially_default_constructible_v<T>);
