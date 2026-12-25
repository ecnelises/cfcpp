/* cf-test
purpose = "Default-construct a join view over a default-initializable empty view."
clauses = ["range.join.overview", "range.join.view"]
mode = "constexpr"
*/
#include <ranges>
using Rows = std::ranges::empty_view<std::ranges::single_view<int>>;
using V = std::ranges::join_view<Rows>;
static_assert(std::default_initializable<V>);
static_assert(V{}.empty());
