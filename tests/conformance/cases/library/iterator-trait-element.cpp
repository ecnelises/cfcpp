/* cf-test
purpose = "A lone element_type names the unqualified value type"
clauses = ["readable.traits"]
mode = "constexpr"
*/
#include <iterator>
struct X {
  using element_type = const long;
};
static_assert(std::is_same_v<std::iter_value_t<X>, long>);
