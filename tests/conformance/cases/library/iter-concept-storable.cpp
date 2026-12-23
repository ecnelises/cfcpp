/* cf-test
purpose = "Require both an intermediate value and a writable destination for permutation"
clauses = ["alg.req.ind.copy","alg.req.ind.move","alg.req.permutable"]
mode = "constexpr"
*/
#include <iterator>
static_assert(std::indirectly_copyable_storable<const int *, int *>);
static_assert(std::indirectly_movable_storable<int *, int *>);
static_assert(std::permutable<int *>);
static_assert(!std::permutable<const int *>);
