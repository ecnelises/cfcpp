/* cf-test
purpose = "Single and variadic common_type decay and promote in left-to-right order"
clauses = ["meta.trans.other","conv.array"]
mode = "constexpr"
*/
#include <type_traits>
static_assert(std::is_same_v<std::common_type_t<int, int>, int>);
static_assert(
    std::is_same_v<std::common_type_t<const int &, short, double>, double>);
static_assert(std::is_same_v<std::common_type_t<int (&)[2]>, int *>);
