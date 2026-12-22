/* cf-test
purpose = "The lvalue common reference includes both cv qualifiers even when neither contains the other"
clauses = ["meta.trans.other","expr.cond"]
mode = "constexpr"
*/
#include <type_traits>
static_assert(
    std::is_same_v<std::common_reference_t<const int &, volatile int &>,
                   const volatile int &>);
static_assert(
    std::is_same_v<std::common_reference_t<int &, const int &>, const int &>);
