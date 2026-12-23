/* cf-test
purpose = "Merge readable sequences only into a writable output"
clauses = ["alg.req.mergeable"]
mode = "constexpr"
*/
#include <iterator>
static_assert(std::mergeable<const int *, const int *, int *>);
static_assert(!std::mergeable<int *, int *, const int *>);
