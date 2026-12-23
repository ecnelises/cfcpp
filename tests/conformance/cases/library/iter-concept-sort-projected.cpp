/* cf-test
purpose = "Sort an unordered record through a member projection"
clauses = ["alg.req.sortable","projected"]
mode = "constexpr"
*/
#include <iterator>
struct R {
  int i;
};
static_assert(std::sortable<R *, std::ranges::less, int R::*>);
static_assert(!std::sortable<R *>);
