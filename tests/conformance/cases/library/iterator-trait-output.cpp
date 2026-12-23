/* cf-test
purpose = "The legacy output-only fallback preserves an available difference type"
clauses = ["iterator.traits","output.iterators"]
mode = "constexpr"
*/
#include <iterator>
struct O {
  using difference_type = short;
  O &operator*();
  O &operator++();
  O operator++(int);
};
using Tr = std::iterator_traits<O>;
static_assert(std::is_same_v<Tr::iterator_category, std::output_iterator_tag>);
static_assert(std::is_same_v<Tr::difference_type, short> &&
              std::is_same_v<Tr::value_type, void>);
