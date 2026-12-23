/* cf-test
purpose = "Allow a weak increment on a movable non-default-constructible iterator"
clauses = ["iterator.concept.winc","iterator.concept.inc"]
mode = "constexpr"
years = [23,26]
*/
#include <iterator>
struct I {
  I() = delete;
  explicit I(int);
  using difference_type = int;
  I &operator++();
  void operator++(int);
};
static_assert(std::weakly_incrementable<I>);
static_assert(!std::incrementable<I>);
