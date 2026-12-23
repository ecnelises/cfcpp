/* cf-test
purpose = "Compare a projected member to an unprojected integer"
clauses = ["alg.req.ind.cmp","projected"]
mode = "constexpr"
*/
#include <iterator>
struct R {
  int i;
};
static_assert(
    std::indirectly_comparable<R *, int *, std::ranges::equal_to, int R::*>);
