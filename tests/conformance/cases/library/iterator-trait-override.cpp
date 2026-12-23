/* cf-test
purpose = "An explicit iterator_traits specialization has priority for associated types"
clauses = ["iterator.traits","readable.traits","incrementable.traits"]
mode = "constexpr"
*/
#include <iterator>
struct X {
  using value_type = int;
  using difference_type = int;
};
namespace std {
template <> struct iterator_traits<X> {
  using iterator_category = input_iterator_tag;
  using value_type = long;
  using difference_type = short;
  using pointer = long *;
  using reference = long &;
};
} // namespace std
static_assert(std::is_same_v<std::iter_value_t<X>, long>);
static_assert(std::is_same_v<std::iter_difference_t<X>, short>);
