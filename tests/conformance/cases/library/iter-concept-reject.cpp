/* cf-test
purpose = "Reject invalid expressions by substitution in iterator constraints"
clauses = ["iterator.concept.iterator","iterator.concept.output"]
mode = "constexpr"
*/
#include <iterator>
static_assert(!std::input_iterator<int>);
static_assert(!std::input_iterator<void *>);
static_assert(!std::indirectly_writable<int, int>);
static_assert(!std::output_iterator<void, void>);
