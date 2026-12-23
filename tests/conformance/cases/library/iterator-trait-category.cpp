/* cf-test
purpose = "The declared trait set defaults a missing pointer type to void"
clauses = ["iterator.traits"]
mode = "constexpr"
*/
#include <iterator>
struct X {
  using value_type = int;
  using difference_type = int;
  using reference = int &;
  using iterator_category = std::forward_iterator_tag;
};
using Tr = std::iterator_traits<X>;
static_assert(std::is_same_v<Tr::pointer, void> &&
              std::is_same_v<Tr::difference_type, int>);
