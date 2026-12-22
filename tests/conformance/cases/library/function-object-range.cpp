/* cf-test
purpose = "The six range predicates select constrained equality and total order comparisons"
clauses = ["range.cmp"]
mode = "constexpr"
*/
#include <functional>
static_assert(std::ranges::less{}(4, 5L) && std::ranges::greater{}(5L, 4));
static_assert(std::ranges::less_equal{}(4, 4L) &&
              std::ranges::greater_equal{}(5L, 5));
static_assert(std::ranges::equal_to{}(5, 5L) &&
              std::ranges::not_equal_to{}(4L, 5));
