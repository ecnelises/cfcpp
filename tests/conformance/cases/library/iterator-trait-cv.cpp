/* cf-test
purpose = "Compatible element and value types select their common unqualified type"
clauses = ["readable.traits"]
mode = "constexpr"
*/
#include <iterator>
struct X {
  using value_type = const long;
  using element_type = long;
};
static_assert(std::is_same_v<std::iter_value_t<X>, long>);
