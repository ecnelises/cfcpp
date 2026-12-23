/* cf-test
purpose = "Reject an unsigned difference type for weak incrementability"
clauses = ["iterator.concept.winc"]
mode = "constexpr"
*/
#include <iterator>
struct I {
  using difference_type = unsigned;
  I &operator++();
  I operator++(int);
};
static_assert(!std::weakly_incrementable<I>);
