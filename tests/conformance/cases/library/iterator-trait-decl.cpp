/* cf-test
purpose = "Class members provide associated types through cv-ref normalization"
clauses = ["incrementable.traits","readable.traits"]
mode = "constexpr"
*/
#include <iterator>
struct X {
  using value_type = const long;
  using difference_type = short;
};
static_assert(std::is_same_v<std::iter_value_t<const X &>, long>);
static_assert(std::is_same_v<std::iter_difference_t<X>, short>);
