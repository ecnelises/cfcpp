/* cf-test
purpose = "lower_bound returns the first iterator at which the partition predicate is false."
clauses = ["lower.bound","expr.const"]
mode = "constexpr"
*/
#include <algorithm>
constexpr int data[] = {1, 2, 2, 3};
static_assert(std::lower_bound(data, data + 4, 2) == data + 1);
static_assert(std::lower_bound(data, data + 4, 4) == data + 4);
