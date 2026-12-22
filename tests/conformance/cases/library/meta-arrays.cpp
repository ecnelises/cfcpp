/* cf-test
purpose = "Rank, extent, and element type queries distinguish array dimensions."
clauses = ["meta.unary.prop.query","meta.trans.arr"]
mode = "constexpr"
*/
#include <type_traits>
using A = const short[2][3];
static_assert(std::rank_v<A> == 2);
static_assert(std::extent_v<A, 1> == 3);
static_assert(std::extent_v<A, 2> == 0);
static_assert(std::is_same_v<std::remove_all_extents_t<A>, const short>);
