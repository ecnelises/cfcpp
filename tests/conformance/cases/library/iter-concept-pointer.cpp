/* cf-test
purpose = "Classify pointers to both mutable and const objects as contiguous"
clauses = ["iterator.concept.contiguous","iterator.concept.random.access"]
mode = "constexpr"
*/
#include <iterator>
static_assert(std::contiguous_iterator<int *>);
static_assert(std::contiguous_iterator<const int *>);
