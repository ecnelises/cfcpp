/* cf-test
purpose = "Require writable references and a postincrement write"
clauses = ["iterator.concept.writable","iterator.concept.output"]
mode = "constexpr"
*/
#include <iterator>
static_assert(std::indirectly_writable<int *, int>);
static_assert(std::output_iterator<int *, int>);
static_assert(!std::indirectly_writable<const int *, int>);
