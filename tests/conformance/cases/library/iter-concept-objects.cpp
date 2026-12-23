/* cf-test
purpose = "Reject arrays and pointers without valid unit increments"
clauses = ["iterator.concept.iterator"]
mode = "constexpr"
*/
#include <iterator>
static_assert(!std::input_or_output_iterator<void *>);
static_assert(!std::input_or_output_iterator<int[2]>);
static_assert(!std::input_or_output_iterator<void (*)()>);
