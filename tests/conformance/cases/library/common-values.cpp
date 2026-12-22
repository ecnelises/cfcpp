/* cf-test
purpose = "Prvalue operands preserve void and distinguish references from values"
clauses = ["meta.trans.other","expr.cond"]
mode = "constexpr"
*/
#include <type_traits>
static_assert(std::is_same_v<std::common_reference_t<int, int &>, int>);
static_assert(std::is_same_v<std::common_reference_t<void, void>, void>);
static_assert(std::is_same_v<std::common_reference_t<int &&, int &&>, int &&>);
