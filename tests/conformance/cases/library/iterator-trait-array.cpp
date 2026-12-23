/* cf-test
purpose = "Array value types remove extent and element cv qualifications"
clauses = ["readable.traits"]
mode = "constexpr"
*/
#include <iterator>
static_assert(std::is_same_v<std::iter_value_t<const int[3]>, int>);
static_assert(std::is_same_v<std::iter_value_t<volatile int[]>, int>);
