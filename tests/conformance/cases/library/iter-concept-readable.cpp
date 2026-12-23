/* cf-test
purpose = "Reject reading through a void pointer while accepting object pointers"
clauses = ["iterator.concept.readable"]
mode = "constexpr"
*/
#include <iterator>
static_assert(std::indirectly_readable<int *>);
static_assert(std::indirectly_readable<const int *>);
static_assert(!std::indirectly_readable<void *>);
