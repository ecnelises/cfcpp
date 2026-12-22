/* cf-test
purpose = "An invalid comparison in a dependent simple requirement makes the requirement false."
clauses = ["expr.prim.req.simple","expr.spaceship"]
mode = "constexpr"
*/
#include <compare>
struct X {};
template<class T, class U>
concept Ordered = requires(const T& a, const U& b) { a <=> b; };
static_assert(!Ordered<int, X>);
static_assert(Ordered<int, long>);
static_assert(!Ordered<bool, int>);
