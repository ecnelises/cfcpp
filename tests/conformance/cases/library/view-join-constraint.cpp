/* cf-test
purpose = "The outer range must yield input ranges."
clauses = ["range.join.overview", "range.join.view"]
mode = "constexpr"
*/
#include <ranges>
template<class R> concept Join = requires(R &r) { std::views::join(r); };
static_assert(Join<int[3][1]>);
static_assert(!Join<int[2]> && !Join<int>);
