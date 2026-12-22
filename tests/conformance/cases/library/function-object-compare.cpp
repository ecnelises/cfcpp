/* cf-test
purpose = "All six transparent predicates compare different arithmetic types"
clauses = ["comparisons"]
mode = "constexpr"
*/
#include <functional>
static_assert(std::less<>{}(4, 5L) && std::greater<>{}(5L, 4));
static_assert(std::less_equal<>{}(4, 4u) && std::greater_equal<>{}(5L, 5));
static_assert(std::equal_to<>{}(5, 5L) && std::not_equal_to<>{}(4L, 5));
