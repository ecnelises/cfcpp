/* cf-test
purpose = "Explicit readable and incrementable traits provide associated types without iterator_traits"
clauses = ["readable.traits","incrementable.traits"]
mode = "constexpr"
*/
#include <iterator>
struct Cursor {};
namespace std {
template <> struct incrementable_traits<Cursor> {
  using difference_type = long;
};
template <> struct indirectly_readable_traits<Cursor> {
  using value_type = short;
};
} // namespace std
static_assert(std::is_same_v<std::iter_value_t<Cursor>, short> &&
              std::is_same_v<std::iter_difference_t<Cursor>, long>);
