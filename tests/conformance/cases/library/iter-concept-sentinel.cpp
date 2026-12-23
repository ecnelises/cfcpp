/* cf-test
purpose = "Permit two compatible pointer types to form a sized sentinel pair"
clauses = ["iterator.concept.sentinel","iterator.concept.sizedsentinel"]
mode = "constexpr"
*/
#include <iterator>
static_assert(std::sentinel_for<const int *, int *>);
static_assert(std::sized_sentinel_for<const int *, int *>);
