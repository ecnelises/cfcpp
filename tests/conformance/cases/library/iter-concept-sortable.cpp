/* cf-test
purpose = "Require possible element rearrangement when sorting a sequence"
clauses = ["alg.req.sortable"]
mode = "constexpr"
*/
#include <iterator>
static_assert(std::sortable<int *>);
static_assert(!std::sortable<const int *>);
