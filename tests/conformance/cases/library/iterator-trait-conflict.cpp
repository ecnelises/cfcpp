/* cf-test
purpose = "Inconsistent member types and nonobjects provide no readable value_type"
clauses = ["readable.traits"]
mode = "constexpr"
*/
#include <iterator>
struct X {
  using value_type = long;
  using element_type = int;
};
template <class T>
concept Has = requires { typename std::iter_value_t<T>; };
static_assert(!Has<X> && !Has<void *> && !Has<int>);
