/* cf-test
purpose = "An explicit move constructor is insufficient for move_constructible"
clauses = ["concept.moveconstructible","concept.convertible"]
mode = "constexpr"
*/
#include <concepts>
struct X {
  explicit X(X &&);
};
static_assert(std::constructible_from<X, X> && !std::move_constructible<X>);
