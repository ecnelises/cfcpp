/* cf-test
purpose = "Preserve member reference and iterator difference after projection"
clauses = ["projected"]
mode = "constexpr"
*/
#include <iterator>
struct R {
  int i;
};
using P = std::projected<R *, int R::*>;
static_assert(std::same_as<std::iter_value_t<P>, int>);
static_assert(std::same_as<std::iter_reference_t<P>, int &>);
static_assert(std::same_as<std::iter_difference_t<P>, std::ptrdiff_t>);
