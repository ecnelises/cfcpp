/* cf-test
purpose = "Satisfy none of the three iterator swap alternatives on immutable pointers"
clauses = ["iterator.cust.swap"]
mode = "constexpr"
*/
#include <iterator>
template <class I>
concept Works = requires(I i) { std::ranges::iter_swap(i, i); };
static_assert(!Works<void *>);
static_assert(!Works<int>);
static_assert(!Works<const int *>);
